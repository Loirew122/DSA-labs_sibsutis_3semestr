set terminal pngcairo size 1200,700 enhanced font "Arial,12"
set output "lab3/experiment1.png"
set encoding utf8

set title "Эксперимент 1: время 100 операций"
set xlabel "Количество элементов N"
set ylabel "Время, секунды (логарифмическая шкала)"
set logscale y
set grid xtics ytics
set key outside right center
set format x "%.0f"

plot "lab3/experiment1.dat" using 1:2 with linespoints linewidth 2 pointtype 7 title "Binary extract-min", \
     "lab3/experiment1.dat" using 1:3 with linespoints linewidth 2 pointtype 5 title "Fibonacci extract-min", \
     "lab3/experiment1.dat" using 1:4 with linespoints linewidth 2 pointtype 9 title "Binary decrease-key", \
     "lab3/experiment1.dat" using 1:5 with linespoints linewidth 2 pointtype 11 title "Fibonacci decrease-key"
