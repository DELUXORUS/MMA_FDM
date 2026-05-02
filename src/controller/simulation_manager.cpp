#include <thread>
#include <chrono>
#include <fstream>

#include "simulation_manager.hpp"



void SimulationManager::simulate()
{
    std::ofstream file("simulation_result.txt");

    double dt = model_->get_t(); 
    double cur_time = 0;

    viewer_->display(model_->get_temp_map(), cur_time);
    cur_time += dt;

    while (cur_time <= model_time_)
    {
        model_->solve();
        viewer_->display(model_->get_temp_map(), cur_time);
        exporter_->write(cur_time, model_->get_temp_map());
        
        cur_time += dt;
        // std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}