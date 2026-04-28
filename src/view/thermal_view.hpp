#ifndef THERMAL_VIEW_HPP_
#define THERMAL_VIEW_HPP_


#include <vector>

#include "types.hpp"


class ThermalView
{
    public:
        ThermalView() {};

        void display(const MatrixD& temp_map, double cur_time);

        ~ThermalView() {};
    private:
};


#endif