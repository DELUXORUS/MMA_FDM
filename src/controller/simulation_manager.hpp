#ifndef SIMULATION_MANAGER_HPP_
#define SIMULATION_MANAGER_HPP_


#include <memory>

#include "model/thermal_solver_2d.hpp"
#include "view/thermal_view.hpp"
#include "model/exporter/data_exporter.hpp"


class SimulationManager
{
    public:
        SimulationManager(ThermalSolver2D* model, ThermalView* viewer, DataExporter* exporter, double model_time) 
                        : model_(model), viewer_(viewer), model_time_(model_time), exporter_(exporter) {};

        void simulate();

        ~SimulationManager() {};
    private:
    
    ThermalSolver2D* model_;
    ThermalView* viewer_;
    DataExporter* exporter_;
    double model_time_;
};


#endif