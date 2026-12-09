set encoding utf8
set terminal pngcairo size 1200,720 enhanced font "DejaVu Sans,15"

data = "exp.dat"
set datafile columnheaders

set xlabel "Число ключей, тыс."
set xrange [7:103]
set xtics 10,10,100
set yrange [0:*]
set border 3 linecolor rgb "#64748B"
set tics nomirror out
set grid ytics back linecolor rgb "#DCE3EB"
set key outside top center horizontal

set style line 1 linecolor rgb "#235A9F" linewidth 2.7 pointtype 7 pointsize 1.15
set style line 2 linecolor rgb "#B44A24" linewidth 2.7 pointtype 5 pointsize 1.15

set output "plots/build_time.png"
set title "Время построения хеш-таблицы"
set ylabel "Время, мс"
plot data using ($1/1000):2 with linespoints linestyle 1 title "Универсальное хеширование", \
     data using ($1/1000):3 with linespoints linestyle 2 title "Совершенное хеширование (FKS)"

set output "plots/search_hit.png"
set title "Успешный поиск"
set ylabel "Время на запрос, нс"
plot data using ($1/1000):4 with linespoints linestyle 1 title "Универсальное хеширование", \
     data using ($1/1000):5 with linespoints linestyle 2 title "Совершенное хеширование (FKS)"

set output "plots/search_miss.png"
set title "Неуспешный поиск"
plot data using ($1/1000):6 with linespoints linestyle 1 title "Универсальное хеширование", \
     data using ($1/1000):7 with linespoints linestyle 2 title "Совершенное хеширование (FKS)"

set output "plots/memory.png"
set title "Память готовой хеш-таблицы"
set ylabel "Память, МиБ"
set format y "%.1f"
plot data using ($1/1000):($8/1048576) with linespoints linestyle 1 title "Универсальное хеширование", \
     data using ($1/1000):($9/1048576) with linespoints linestyle 2 title "Совершенное хеширование (FKS)"

unset output
