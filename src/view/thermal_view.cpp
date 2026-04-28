#include <iostream>
#include <iomanip>

#include "thermal_view.hpp"



void ThermalView::display(const MatrixD& temp_map, double cur_time)
{
    std::cout << "\033[H\033[2J\033[3J";

    if (temp_map.empty()) return;

    const int cell_width = 10;
    size_t num_cols = temp_map[0].size();
    std::string separator(num_cols * cell_width, '=');

    std::cout << "\033[1;34m";
    std::cout << " TIME: " << std::fixed << std::setprecision(2) << cur_time << " s" << std::endl;
    std::cout << "\033[0m"; 
    std::cout << separator << std::endl;

    for (const auto& row : temp_map)
    {
        for (double temp : row)
        {
            if (temp > 80.0) std::cout << "\033[31m"; 
            else if (temp < 40.0) std::cout << "\033[36m";

            std::cout << std::setw(cell_width) << std::fixed << std::setprecision(2) << temp;
            std::cout << "\033[0m";
        }
        std::cout << "\n";
    }

    std::cout << separator << std::endl;
    std::cout << std::flush;
}