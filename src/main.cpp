/*     
С помощью  неявной разностной схемы решить нестационарное уравнение теплопроводности для прямоугольной пластины  размером  3*7см.   
Начальное значение температуры пластины -  0 градусов.
Граничные условия следующие: правая граница теплоизолирована, на остальной части границы температура 100 градусов.
При выводе результатов показать динамику изменения температуры (например с помощью цветовой гаммы).
Отчет должен содержать: текст программы, рисунок объекта с распределением температуры в момент времени 15 сек. 
Сравнение результатов расчета с результатами, полученными с помощью пакета ANSYS.
*/

#include <iostream>
#include <memory>
#include <string>

#include "controller/simulation_manager.hpp"
#include "model/thermal_solver_2d.hpp"
#include "model/exporter/plot_exporter.hpp"
#include "view/thermal_view.hpp"


int main(int argc, char **argv)
{
    // Длина и ширина пластины
    int width = 5;
    int height = 5;

    // Шаги
    double dx = 0.5; 
    double dy = 0.5;
    double dt = 0.1;

    // Время моделирования
    double model_time = 10;

    // Граничное условие Дирехле
    double direchlet_bound_cond = 700;

    // Начальная температура
    double init_temp = 20;

    PropertiesPlate settings = {width, height, dx, dy, dt, direchlet_bound_cond, init_temp};
    ThermalSolver2D* model = new ThermalSolver2D(settings);
    ThermalView* viewer = new ThermalView();

    std::string file_name = "simulation_result.txt";
    DataExporter* exporter = new PlotExporter(file_name);
    SimulationManager controller(model, viewer, exporter, model_time);

    controller.simulate();
}