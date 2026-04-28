add_library(controller_lib STATIC simulation_manager.cpp)

# Контроллер — это "клей", он связывает модель и отображение
target_link_libraries(controller_lib PRIVATE model_lib view_lib)