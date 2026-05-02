#include "plot_exporter.hpp"


void PlotExporter::write(double time, const MatrixD& grid)
{
    if (!outFile.is_open()) 
    {
        return;
    }
        // Логика gnuplot: X, Y, Temp
        for (size_t i = 0; i < grid.size(); ++i) 
        {
            for (size_t j = 0; j < grid[i].size(); ++j) 
            {
                outFile << i << " " << j << " " << grid[i][j] << "\n";
            }

            outFile << "\n"; // Пустая строка после каждого ряда
        }

        outFile << "\n\n"; // Две пустые строки между кадрами (шагами времени)
}