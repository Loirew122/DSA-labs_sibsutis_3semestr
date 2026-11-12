set terminal pngcairo size 1000,600
set output 'lookup.png'
set title 'Radix tree: время rtree\_lookup'
set xlabel 'Количество элементов'
set ylabel 'Время одного вызова, с'
set grid
set key left top
set format y '%.1e'
set yrange [0:*]
plot 'exp_lookup.txt' using 1:2 with linespoints pt 7 title 'radix tree'
