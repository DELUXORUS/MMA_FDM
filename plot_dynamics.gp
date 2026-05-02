# 1. Настройка терминала (вывод в GIF)
set terminal gif animate delay 10 size 800,600
set output 'thermal_simulation.gif'

# 2. Оформление цветовой карты
set view map               # Вид сверху
set size ratio 1          # Сохраняем пропорции
set palette rgbformulae 33,13,10

# 3. Настройка осей (подписи тоже меняем для логики)
set xlabel "Координата Y"
set ylabel "Координата X"
set cblabel "Температура, °C"
# set dgrid3d              # Если данные идут ровной сеткой с пустыми строками, dgrid3d лучше выключить

# 4. Фиксация шкалы
set cbrange [20:100]       

# 5. Подсчет количества кадров
# В stats используем только колонку с температурой (3), чтобы не было ошибок со столбцами
stats 'simulation_result.txt' using 3 nooutput
n_frames = STATS_blocks

# 6. Цикл анимации
print "Начинаю отрисовку кадров: ", n_frames
do for [i=0:n_frames-1] {
    set title sprintf("Распределение температуры | Шаг: %d", i)
    
    # КЛЮЧЕВОЕ ИЗМЕНЕНИЕ: using 2:1:3 (берем 2-й столбец для X, 1-й для Y)
    splot 'simulation_result.txt' index i using 2:1:3 with pm3d notitle
}

print "Готово! Проверь файл thermal_simulation.gif"