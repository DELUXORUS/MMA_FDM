#include <cmath>
#include <algorithm>
#include <iostream>
#include "thermal_solver_2d.hpp"

ThermalSolver2D::ThermalSolver2D(PropertiesPlate& settings)
{
    width_ = settings.width;
    height_ = settings.height;
    dx_ = settings.dx;
    dy_ = settings.dy;
    dt_ = settings.dt;
    direchlet_bound_cond_ = settings.direchlet_bound_cond;

    nx_ = std::round(width_ / dx_) + 1;
    ny_ = std::round(height_ / dy_) + 1;

    // Вектор температур для ВСЕХ узлов (включая границы)
    int total_nodes = nx_ * ny_;
    prev_active_temp_ = std::vector<double>(total_nodes, settings.init_temp);
    
    temp_map_ = MatrixD(ny_, std::vector<double>(nx_, direchlet_bound_cond_));

    // Считаем количество активных узлов для инициализации решателя
    int active_count = 0;
    for(int i = 0; i < ny_; ++i)
        for(int j = 0; j < nx_; ++j)
            if(!is_dirichlet(i, j)) active_count++;

    matrix_coefs_.rows_count = active_count;
    right_part_ = std::vector<double>(active_count, 0.0);
    solver_ = std::make_unique<CgSolver>(active_count);
    
    fill_csr_();
}

void ThermalSolver2D::solve()
{
    update_right_part_();
    // gauss_method_();
    conjugate_gradient_method_();
}

bool ThermalSolver2D::is_dirichlet(int i, int j) const 
{
    if (i == ny_ - 1) return true; // Верх
    if (j == nx_ - 1) return true; // Право
    if (i == 0 && (j * dx_ > width_ / 2.0)) return true; // Правая половина низа
    return false;
}

// Вспомогательная функция для получения "активного" индекса
int ThermalSolver2D::get_active_id(int i, int j) const {
    int id = 0;
    for (int r = 0; r < ny_; ++r) {
        for (int c = 0; c < nx_; ++c) {
            if (is_dirichlet(r, c)) continue;
            if (r == i && c == j) return id;
            id++;
        }
    }
    return -1;
}

void ThermalSolver2D::fill_csr_() 
{
    double rx = dt_ / (dx_ * dx_);
    double ry = dt_ / (dy_ * dy_);

    matrix_coefs_.values.clear();
    matrix_coefs_.col_indices.clear();
    matrix_coefs_.row_ptr.clear();
    matrix_coefs_.row_ptr.push_back(0);

    for (int i = 0; i < ny_; ++i) 
    {
        for (int j = 0; j < nx_; ++j) 
        {
            if (is_dirichlet(i, j)) continue;

            // Базовая диагональ
            double current_d = (1.0 + 2.0 * rx + 2.0 * ry);

            // КОРРЕКЦИЯ НЕЙМАНА: Если мы лежим прямо на краю сетки, значит там изоляция.
            // Физически это означает, что поток туда равен 0, поэтому мы убавляем коэффициент.
            if (i == 0) current_d -= ry; // Лежим на нижней границе
            if (j == 0) current_d -= rx; // Лежим на левой границе
            if (i == ny_ - 1) current_d -= ry; // На верхней (хотя там 700)
            if (j == nx_ - 1) current_d -= rx; // На правой (хотя там 700)

            // 1. Сосед СНИЗУ
            if (i > 0 && !is_dirichlet(i - 1, j)) 
            {
                matrix_coefs_.values.push_back(-ry);
                matrix_coefs_.col_indices.push_back(get_active_id(i - 1, j));
            }

            // 2. Сосед СЛЕВА
            if (j > 0 && !is_dirichlet(i, j - 1)) 
            {
                matrix_coefs_.values.push_back(-rx);
                matrix_coefs_.col_indices.push_back(get_active_id(i, j - 1));
            }

            // 3. ЦЕНТР (Кладём уже скорректированную диагональ)
            matrix_coefs_.values.push_back(current_d);
            matrix_coefs_.col_indices.push_back(get_active_id(i, j));

            // 4. Сосед СПРАВА
            if (j < nx_ - 1 && !is_dirichlet(i, j + 1)) 
            {
                matrix_coefs_.values.push_back(-rx);
                matrix_coefs_.col_indices.push_back(get_active_id(i, j + 1));
            }

            // 5. Сосед СВЕРХУ
            if (i < ny_ - 1 && !is_dirichlet(i + 1, j)) 
            {
                matrix_coefs_.values.push_back(-ry);
                matrix_coefs_.col_indices.push_back(get_active_id(i + 1, j));
            }

            matrix_coefs_.row_ptr.push_back(static_cast<int>(matrix_coefs_.values.size()));
        }
    }
}

void ThermalSolver2D::update_right_part_() 
{
    double rx = dt_ / (dx_ * dx_);
    double ry = dt_ / (dy_ * dy_);
    double T_bound = direchlet_bound_cond_; 

    right_part_.clear(); 

    for (int i = 0; i < ny_; ++i) 
    {
        for (int j = 0; j < nx_; ++j) 
        {
            if (is_dirichlet(i, j)) continue;

            double b_val = prev_active_temp_[i * nx_ + j];

            if (i < ny_ - 1 && is_dirichlet(i + 1, j)) b_val += ry * T_bound; 
            if (j < nx_ - 1 && is_dirichlet(i, j + 1)) b_val += rx * T_bound; 
            if (i > 0 && is_dirichlet(i - 1, j))       b_val += ry * T_bound;

            right_part_.push_back(b_val);
        }
    }
}

void ThermalSolver2D::conjugate_gradient_method_()
{
    std::vector<double> x = solver_->solve(matrix_coefs_, right_part_, cg_config_);
    
    int x_idx = 0;
    for (int i = 0; i < ny_; ++i) {
        for (int j = 0; j < nx_; ++j) {
            if (!is_dirichlet(i, j)) {
                prev_active_temp_[i * nx_ + j] = x[x_idx++];
            }
        }
    }
}

MatrixD ThermalSolver2D::get_temp_map()
{
    for (int i = 0; i < ny_; ++i) {
        for (int j = 0; j < nx_; ++j) {
            if (is_dirichlet(i, j)) {
                temp_map_[(ny_ - 1) - i][j] = direchlet_bound_cond_;
            } else {
                temp_map_[(ny_ - 1) - i][j] = prev_active_temp_[i * nx_ + j];
            }
        }
    }
    return temp_map_;
}