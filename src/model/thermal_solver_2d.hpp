#ifndef THERMAL_SOLVER_2D_HPP_
#define THERMAL_SOLVER_2D_HPP_


#include <vector>
#include <memory>
#include <fstream>

#include "types.hpp"
#include "math/cg_solver.hpp"


struct PropertiesPlate
{
    int width;
    int height;
    double dx;
    double dy;
    double dt;
    double direchlet_bound_cond;
    double init_temp;
};


class ThermalSolver2D
{
    public:
        ThermalSolver2D(PropertiesPlate& settings);

        void solve();
        double get_t() { return dt_; };
        MatrixD get_temp_map();
        
        ~ThermalSolver2D() {};
    private:
        void fill_csr_();
        void conjugate_gradient_method_();
        void update_right_part_();
        bool is_dirichlet(int i, int j) const;
        int get_active_id(int i, int j) const;

        int width_;
        int height_;
        int nx_;
        int ny_;
        int nx_active_;
        int ny_active_;
        double dx_;
        double dy_;
        double dt_;
        double direchlet_bound_cond_;

        std::unique_ptr<CgSolver> solver_;
        CgSettings cg_config_;
        CsrMatrix matrix_coefs_;
        std::vector<double> right_part_;
        std::vector<double> prev_active_temp_;                          // T11 T21 T12 T22
        MatrixD temp_map_;
};

#endif