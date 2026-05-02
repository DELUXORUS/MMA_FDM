cmake_minimum_required(VERSION 3.10)
project(ThermalSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Указываем, что точка отсчета для всех инклудов — папка src
# Это позволит всем файлам видеть друг друга без длинных путей
include_directories(src)

# Добавляем подпапки. CMake найдет в них свои CMakeLists.txt
add_subdirectory(src/model)
add_subdirectory(src/view)
add_subdirectory(src/controller)

# Твой main лежит в src
add_executable(${PROJECT_NAME} src/main.cpp)

# Линкуем библиотеки к исполняемому файлу
target_link_libraries(${PROJECT_NAME} PRIVATE 
    controller_lib 
    view_lib 
    model_lib
)

configure_file(plot_dynamics.gp ${CMAKE_BINARY_DIR}/plot_dynamics.gp COPYONLY)