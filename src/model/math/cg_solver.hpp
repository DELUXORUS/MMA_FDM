#ifndef CG_SOLVER_HPP_
#define CG_SOLVER_HPP_


#include <vector>

#include "model/csr_matrix.hpp"


struct CgSettings
{
    double accuract = 1e-8;
    int max_iteration = 10000;
};


class CgSolver
{
    public:
        CgSolver(int system_size);

        std::vector<double> solve(const CsrMatrix& a, 
                                  const std::vector<double> b,
                                  const CgSettings& settings);

        ~CgSolver() {};
    private:
        std::vector<double> r_;
        std::vector<double> p_;
        std::vector<double> ap_;
};


#endif