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

set output "plots/collisions.png"
set title "Построение таблиц: среднее за 100 прогонов"
set ylabel "Число коллизий или повторов"
set format y "%.0f"
set style line 3 linecolor rgb "#16745F" linewidth 2.7 pointtype 9 pointsize 1.15
set style line 4 linecolor rgb "#235A9F" linewidth 5 pointtype 7 pointsize 1.55
set style line 5 linecolor rgb "#B44A24" linewidth 4 dashtype (16,12) pointtype 5 pointsize 0.9
plot "collisions.dat" using ($1/1000):2 with linespoints linestyle 4 title "Цепочки", \
     "" using ($1/1000):3 with linespoints linestyle 5 title "FKS: первый уровень", \
     "" using ($1/1000):4 with linespoints linestyle 3 title "FKS: повторы на 2-м уровне"
unset output

set output "plots/collisions_final.png"
set title "Готовые таблицы: среднее за 100 прогонов"
set ylabel "Число ключей сверх первого в занятой ячейке"
set yrange [-1000:*]
set ytics 0,5000
plot "collisions.dat" using ($1/1000):2 with linespoints linestyle 1 title "Цепочки", \
     "" using ($1/1000):5 with linespoints linestyle 2 title "FKS: конечные ячейки"
unset output
