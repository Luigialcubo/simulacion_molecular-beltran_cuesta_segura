N   = 4
b   = 1.0
kT  = 1.0
ke  = 1000.0

# Función de Langevin
L(u) = 1.0/tanh(u) - 1.0/u

# Teórica con enlaces rígidos
R_rig(F) = (N-1) * b * L(F*b/kT)

# Teórica con enlaces elásticos: Langevin + estiramiento de Hooke
R_ela(F) = (N-1) * ( b*L(F*b/kT) + (F/ke) * (1.0 - 2.0*L(F*b/kT)/(F*b/kT)) )

set xlabel "F"
set ylabel "<R_{ee,x}>"
set title sprintf("N = %d, k_e = %g, k_BT = %g", N, ke, kT)
set key bottom right
set samples 1000
set xrange [0.01:*]

plot "resultados/fuerza_N4_eta0.1.dat" u 2:3 w p pt 7 ps 1.5 lc rgb "red" t "Simulacion", \
     R_rig(x) w l lw 2 dt 2 lc rgb "gray"  t "Langevin (enlaces rigidos)", \
     R_ela(x) w l lw 2      lc rgb "blue"  t "Langevin (enlaces elasticos)"