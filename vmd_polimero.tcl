# vmd_polimero.tcl
# Uso (en VMD: Extensions > Tk Console):
#   cd "ruta/a/resultados"
#   source vmd_polimero.tcl
#   polimero polimero_N8.xyz 8
#   hacer_frames N8          (opcional, si Movie Maker no te deja hacer GIF)

proc polimero {fichero N} {
    # Cargamos todos los frames de la trayectoria
    mol new $fichero type xyz waitfor all
    set sel [atomselect top all]

    # VMD adivina enlaces por distancia (y une monómeros que no tocan).
    # Los quitamos y ponemos solo los enlaces reales: i -- i+1
    set enlaces {}
    for {set i 0} {$i < $N} {incr i} {
        set vecinos {}
        if {$i > 0}          { lappend vecinos [expr {$i - 1}] }
        if {$i < $N - 1}     { lappend vecinos [expr {$i + 1}] }
        lappend enlaces $vecinos
    }
    $sel setbonds $enlaces

    # Guardamos el índice del monómero en "beta" para colorear en degradado
    # (azul = un extremo, rojo = el otro)
    set betas {}
    for {set i 0} {$i < $N} {incr i} { lappend betas $i }
    $sel set beta $betas
    $sel set radius 0.25
    $sel delete

    # Representación: bolas (coloreadas por beta) + palitos grises
    mol delrep 0 top
    mol representation VDW 1.0 20
    mol color Beta
    mol addrep top
    mol representation Bonds 0.08 20
    mol color ColorID 2
    mol addrep top

    color scale method BGR
    color Display Background white
    display projection Orthographic
    axes location Off
    display resetview
    animate goto 0
}

# Alternativa a Movie Maker: guarda una imagen por frame.
# Luego, con ImageMagick:  magick -delay 5 -loop 0 N8_*.tga polimero_N8.gif
proc hacer_frames {prefijo} {
    set n [molinfo top get numframes]
    for {set i 0} {$i < $n} {incr i} {
        animate goto $i
        render TachyonInternal [format "%s_%04d.tga" $prefijo $i]
    }
    puts "Guardados $n frames"
}
