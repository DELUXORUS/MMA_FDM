    #include <cmath>

    #include "cg_solver.hpp"


    double dot_product(const std::vector<double>& v1, const std::vector<double>& v2) {
        double res = 0.0;
        for (size_t i = 0; i < v1.size(); ++i) {
            res += v1[i] * v2[i];
        }
        return res;
    }


    CgSolver::CgSolver(int system_size) 
    {
        r_.resize(system_size);
        p_.resize(system_size);
        ap_.resize(system_size);
    }

std::vector<double> CgSolver::solve(const CsrMatrix& a, 
                                    const std::vector<double> b,
                                    const CgSettings& settings)
{
    int n = static_cast<int>(b.size());
    
    // Защита: если размеры не совпадают, меняем размер рабочих векторов
    if (r_.size() != n) {
        r_.resize(n);
        p_.resize(n);
        ap_.resize(n);
    }

    std::vector<double> x(n, 0.0); 

    for (int i = 0; i < n; ++i) {
        r_[i] = b[i];
        p_[i] = r_[i];
    }

    double rho_old = dot_product(r_, r_);
    
    // Если начальная невязка уже нулевая (например, b — нулевой вектор)
    if (rho_old < 1e-20) return x;

    for (int iter = 0; iter < settings.max_iteration; ++iter) {
        a.multiply(p_, ap_);

        double p_ap = dot_product(p_, ap_);
        
        // КРИТИЧНО: Защита от деления на 0
        if (std::abs(p_ap) < 1e-20) break; 
        
        double alpha = rho_old / p_ap;

        for (int i = 0; i < n; ++i) {
            x[i] += alpha * p_[i];
            r_[i] -= alpha * ap_[i];
        }

        double rho_new = dot_product(r_, r_);
        
        // Проверка сходимости по норме невязки
        if (std::sqrt(rho_new) < settings.accuract) break;

        // Защита для beta
        if (std::abs(rho_old) < 1e-20) break;
        
        double beta = rho_new / rho_old;
        for (int i = 0; i < n; ++i) {
            p_[i] = r_[i] + beta * p_[i];
        }

        rho_old = rho_new;
    }

    return x;
}