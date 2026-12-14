set terminal pngcairo size 800,500 enhanced font 'Arial,11'
set grid
set yrange [0:105]
set xlabel "Époque"
set ylabel "Accuracy train (%)"
set key bottom right

# Graphique 1 
set output "courbe_normalisation.png"
set title "Convergence avec et sans normalisation (champignons200, lr = 0.1)"
plot "sans_norm.dat" using 1:2 with lines lw 2 lc rgb "#d95f02" title "Sans normalisation", \
     "avec_norm.dat" using 1:2 with lines lw 2 lc rgb "#1b9e77" title "Avec normalisation"

# Graphique 2 
set output "courbe_shuffle.png"
set title "Convergence avec et sans shuffle (champignons200 sorted, lr = 0.1)"
plot "sans_shuffle.dat" using 1:2 with lines lw 2 lc rgb "#7570b3" title "Sans shuffle", \
     "avec_shuffle.dat" using 1:2 with lines lw 2 lc rgb "#1b9e77" title "Avec shuffle"
