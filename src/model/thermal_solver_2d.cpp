#include <cmath>

#include "thermal_solver_2d.hpp"


ThermalSolver2D::ThermalSolver2D(PropertiesPlate& settings)
{
    width_ = settings.width;
    height_ = settings.height;
    dx_ = settings.dx;
    dy_ = settings.dy;
    dt_ = settings.dt;
    direchlet_bound_cond_ = settings.direchlet_bound_cond;

    nx_ = (width_ / dx_) + 1;
    ny_ = (height_ / dy_) + 1;

    nx_active_ = nx_ - 2;
    ny_active_ = ny_ - 2;

    int size_system = nx_active_ * ny_active_;

    prev_active_temp_ = std::vector<double>(size_system, 0);
    temp_map_ = MatrixD(ny_, std::vector<double>(nx_, 100));
    // matrix_coefs_ = MatrixD(nx_active_ * ny_active_, std::vector<double>(nx_active_ * ny_active_, 0));
    right_part_ = std::vector<double>(size_system, 0);
    solver_ = std::make_unique<CgSolver>(size_system);
    matrix_coefs_.rows_count = size_system;
    
    fill_csr_();
    // fill_system_();
}

void ThermalSolver2D::solve()
{
    update_right_part_();
    // gauss_method_();
    conjugate_gradient_method_();
}

// void ThermalSolver2D::fill_system_()
// {
//     std::fill(right_part_.begin(), right_part_.end(), 0);
// 
//     double rx = dt_ / (dx_ * dx_);
//     double ry = dt_ / (dy_ * dy_);
//     double d = (1 + 2 * rx + 2 * ry);
// 
//     for (int i = 0; i < ny_active_; ++i) 
//     {
//         for (int j = 0; j < nx_active_; ++j) 
//         {
//             // ВАЖНО: Вычисляем индекс СТРОКИ матрицы, которую сейчас заполняем
//             int idx = i * nx_active_ + j; 
// 
//             // --- ПРАВИЛО 1: ДИАГОНАЛЬ ---
//             // По умолчанию ставим d, но если мы на правом краю (i == Nx_act - 1) 
//             // и там изоляция — вычитаем rx
//             if (j == nx_active_ - 1) 
//             {
//                 matrix_coefs_[idx][idx] = d - rx;
//             } 
//             else 
//             {
//                 matrix_coefs_[idx][idx] = d;
//             }
// 
//             // --- ПРАВИЛО 2: СОСЕД СЛЕВА ---
//             if (j > 0) 
//             {
//                 // Если j > 0, значит слева есть другой активный узел
//                 int col_left = idx - 1;
//                 matrix_coefs_[idx][col_left] = -rx;
//             } 
//             else 
//             {
//                 // Если j == 0, слева граница Дирихле (100)
//                 right_part_[idx] += rx * direchlet_bound_cond_;
//             }
// 
//             // --- ПРАВИЛО 3: СОСЕД СПРАВА ---
//             if (j < nx_active_ - 1) 
//             {
//                 // Если j не последний, справа есть активный узел
//                 int col_right = idx + 1;
//                 matrix_coefs_[idx][col_right] = -rx;
//             }
//             // Если j == Nx_act - 1, справа изоляция — мы её уже учли в ПРАВИЛЕ 1!
// 
//             // --- ПРАВИЛО 4: СОСЕД СНИЗУ ---
//             if (i > 0) 
//             {
//                 int col_down = (i - 1) * nx_active_ + j;
//                 matrix_coefs_[idx][col_down] = -ry;
//             } 
//             else 
//             {
//                 // Граница Дирихле снизу
//                 right_part_[idx] += ry * direchlet_bound_cond_;
//             }
// 
//             // --- ПРАВИЛО 5: СОСЕД СВЕРХУ ---
//             if (i < ny_active_ - 1) 
//             {
//                 int col_up = (i + 1) * nx_active_ + j;
//                 matrix_coefs_[idx][col_up] = -ry;
//             } 
//             else 
//             {
//                 // Граница Дирихле сверху
//                 right_part_[idx] += ry * direchlet_bound_cond_;
//             }
// 
//             right_part_[idx] += prev_active_temp_[idx];
//         }
//     }
// }

void ThermalSolver2D::fill_csr_()
{
    double rx = dt_ / (dx_ * dx_);
    double ry = dt_ / (dy_ * dy_);
    double d = (1 + 2 * rx + 2 * ry);

    matrix_coefs_.row_ptr.push_back(0);

    for (int i = 0; i < ny_active_; ++i) {
        for (int j = 0; j < nx_active_; ++j) {
            int idx = i * nx_active_ + j;

            // 1. Сосед СНИЗУ (i-1) - индекс самый маленький
            if (i > 0) 
            {
                matrix_coefs_.values.push_back(-ry);
                matrix_coefs_.col_indices.push_back(idx - nx_active_);
            } 

            // 2. Сосед СЛЕВА (j-1)
            if (j > 0) 
            {
                matrix_coefs_.values.push_back(-rx);
                matrix_coefs_.col_indices.push_back(idx - 1);
            } 

            // 3. ЦЕНТР (Диагональ)
            double diag = d;
            if (j == nx_active_ - 1) 
            {
                diag -= rx; // Условие Неймана (изоляция) справа
            }

            matrix_coefs_.values.push_back(diag);
            matrix_coefs_.col_indices.push_back(idx);

            // 4. Сосед СПРАВА (j+1)
            if (j < nx_active_ - 1) 
            {
                matrix_coefs_.values.push_back(-rx);
                matrix_coefs_.col_indices.push_back(idx + 1);
            }

            // 5. Сосед СВЕРХУ (i+1)
            if (i < ny_active_ - 1) 
            {
                matrix_coefs_.values.push_back(-ry);
                matrix_coefs_.col_indices.push_back(idx + nx_active_);
            } 

            matrix_coefs_.row_ptr.push_back(static_cast<int>(matrix_coefs_.values.size()));
        }
    }
}

void ThermalSolver2D::update_right_part_() {
    double rx = dt_ / (dx_ * dx_);
    double ry = dt_ / (dy_ * dy_);

    std::fill(right_part_.begin(), right_part_.end(), 0.0);

    for (int i = 0; i < ny_active_; ++i) {
        for (int j = 0; j < nx_active_; ++j) {
            int idx = i * nx_active_ + j;

            // Влияние границ Дирихле
            if (j == 0) right_part_[idx] += rx * direchlet_bound_cond_; // Лево
            if (i == 0) right_part_[idx] += ry * direchlet_bound_cond_; // Низ
            if (i == ny_active_ - 1) right_part_[idx] += ry * direchlet_bound_cond_; // Верх

            // Важно: Справа (j == nx_active_ - 1) у нас Нейман (изоляция). 
            // В правой части b он никак не проявляется, так как градиент 0.

            // Добавляем значение с предыдущего временного слоя
            right_part_[idx] += prev_active_temp_[idx];
        }
    }
}

// void ThermalSolver2D::gauss_method_()
// {
//     MatrixD matrix_coefs = matrix_coefs_;
//     std::vector<double> right_part = right_part_;
// 
//     int n = right_part.size();
// 
//     // Прямой ход
//     for (int i = 0; i < n; i++) {
//         int maxRow = i;
//         for (int k = i + 1; k < n; k++) {
//             if (std::abs(matrix_coefs[k][i]) > std::abs(matrix_coefs[maxRow][i])) maxRow = k;
//         }
//         std::swap(matrix_coefs[i], matrix_coefs[maxRow]);
//         std::swap(right_part[i], right_part[maxRow]);
// 
//         for (int k = i + 1; k < n; k++) {
//             double factor = matrix_coefs[k][i] / matrix_coefs[i][i];
//             right_part[k] -= factor * right_part[i];
//             for (int j = i; j < n; j++) {
//                 matrix_coefs[k][j] -= factor * matrix_coefs[i][j];
//             }
//         }
//     }
// 
//     // Обратный ход
//     for (int i = n - 1; i >= 0; i--) {
//         double sum = 0;
//         for (int j = i + 1; j < n; j++) {
//             sum += matrix_coefs[i][j] * prev_active_temp_[j];
//         }
//         prev_active_temp_[i] = (right_part[i] - sum) / matrix_coefs[i][i];
//     }
// }

void ThermalSolver2D::conjugate_gradient_method_()
{
    prev_active_temp_ = solver_->solve(matrix_coefs_, right_part_, cg_config_);
}

MatrixD ThermalSolver2D::get_temp_map()
{
    for (int i = 0; i < ny_active_ ; ++i)
    {
        for (int j = 0; j < nx_active_; ++j)
        {
            int idx = i * nx_active_ + j;

            int row = (ny_ - 1) - (i + 1);
            int col = 1 + j;

            temp_map_[row][col] = prev_active_temp_[idx];
        }
    }

    for (int i = 1; i < ny_ - 1; ++i) 
    {
        temp_map_[i][nx_ - 1] = temp_map_[i][nx_ - 2];
    }

    return temp_map_;
}