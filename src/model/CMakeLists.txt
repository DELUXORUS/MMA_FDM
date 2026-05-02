add_subdirectory(math)
add_subdirectory(exporter)

# Собираем физику. Хедер csr_matrix.hpp подхватится автоматически
add_library(model_lib STATIC thermal_solver_2d.cpp)

# Физика зависит от математики
target_link_libraries(model_lib PUBLIC math_lib 
                                       exporter_lib)