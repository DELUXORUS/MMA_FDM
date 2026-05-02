#ifndef PLOT_EXPORTER_HPP_
#define PLOT_EXPORTER_HPP_


#include <fstream>

#include "data_exporter.hpp"


class PlotExporter : public DataExporter {
public:
    PlotExporter(const std::string& filename) : DataExporter(filename) {}
    void write(double time, const MatrixD& grid) override;
};

#endif