#ifndef SIMULATION_MANAGER_HPP_
#define SIMULATION_MANAGER_HPP_


#include <memory>

#include "model/thermal_solver_2d.hpp"
#include "view/thermal_view.hpp"


class SimulationManager
{
    public:
        SimulationManager(ThermalSolver2D* model, ThermalView* viewer, double model_time) 
                        : model_(model), viewer_(viewer), model_time_(model_time) {};

        void simulate();

        ~SimulationManager() {};
    private:
    
    ThermalSolver2D* model_;
    ThermalView* viewer_;
    double model_time_;
};


#endif