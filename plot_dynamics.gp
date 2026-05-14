# 1. Настройка терминала (вывод в GIF)
set terminal gif animate delay 10 size 800,600
set output 'thermal_simulation.gif'

# 2. Оформление цветовой карты
set view map               # Вид сверху
set size ratio 1           # Сохраняем пропорции
set palette rgbformulae 33,13,10

# 3. Настройка осей
set xlabel "Координата Y"
set ylabel "Координата X"
set cblabel "Температура, °C"

# КЛЮЧЕВОЕ ИЗМЕНЕНИЕ 1: Разворачиваем вертикальную ось, чтобы (0,0) был слева снизу
set yrange [*:*] reverse

# 4. Фиксация шкалы (ВАЖНО: обновил до 700, так как у тебя новые граничные условия!)
set cbrange [20:700]       

# 5. Подсчет количества кадров
stats 'simulation_result.txt' using 3 nooutput
n_frames = STATS_blocks

# 6. Цикл анимации
print "Начинаю отрисовку кадров: ", n_frames
do for [i=0:n_frames-1] {
    set title sprintf("Распределение температуры | Шаг: %d", i)
    
    # КЛЮЧЕВОЕ ИЗМЕНЕНИЕ 2: Оставляем using 2:1:3 для нужной ориентации пластины
    splot 'simulation_result.txt' index i using 2:1:3 with pm3d notitle
}

print "Готово! Проверь файл thermal_simulation.gif"