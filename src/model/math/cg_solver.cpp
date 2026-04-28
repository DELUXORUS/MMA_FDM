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
    std::vector<double> x(n, 0.0); // Начальное приближение (обычно нули)

    // 1. Инициализация: r = b - A*x. 
    // Если x0 = 0, то r = b.
    for (int i = 0; i < n; ++i) {
        r_[i] = b[i];
        p_[i] = r_[i]; // Начальное направление поиска p = r
    }

    double rho_old = dot_product(r_, r_);
    
    // Ограничение по итерациям (можно вынести в настройки)
    // const int max_iter = 10000; 

    for (int iter = 0; iter < settings.max_iteration; ++iter) {
        // Проверка сходимости: если норма невязки достаточно мала
        if (std::sqrt(rho_old) < settings.accuract) {
            break;
        }

        // 2. ap = A * p
        a.multiply(p_, ap_);

        // 3. alpha = (r, r) / (p, Ap)
        double p_ap = dot_product(p_, ap_);
        if (std::abs(p_ap) < 1e-18) break; // Защита от деления на 0
        
        double alpha = rho_old / p_ap;

        // 4. Обновление решения и невязки
        // x = x + alpha * p
        // r = r - alpha * ap
        for (int i = 0; i < n; ++i) {
            x[i] += alpha * p_[i];
            r_[i] -= alpha * ap_[i];
        }

        double rho_new = dot_product(r_, r_);
        
        // 5. Обновление направления поиска
        // beta = rho_new / rho_old
        // p = r + beta * p
        double beta = rho_new / rho_old;
        for (int i = 0; i < n; ++i) {
            p_[i] = r_[i] + beta * p_[i];
        }

        rho_old = rho_new;
    }

    return x;
}