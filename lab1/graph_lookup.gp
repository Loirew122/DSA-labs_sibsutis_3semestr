set terminal pngcairo size 1000,600
set output 'all.png'
set xlabel 'Количество элементов'
set ylabel 'Время одного вызова, с'
set grid
set key left top
set logscale y
plot 'exp_lookup.txt' using 1:2 with linespoints title 'bstree, средний', \
     'exp_lookup.txt' using 1:3 with linespoints title 'rbtree, средний', \
     'exp_lookup.txt' using 1:4 with linespoints title 'bstree, худший', \
     'exp_lookup.txt' using 1:5 with linespoints title 'rbtree, худший'