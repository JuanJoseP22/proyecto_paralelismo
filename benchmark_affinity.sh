#!/bin/bash

# ==========================================
# Benchmark OpenMP Affinity
# Mandelbrot + Convolución
# ==========================================

EXEC=./mandelbrot_openmp

THREADS=8

OUTPUT=affinity_results.csv

# ==========================================
# Configuraciones a probar
# ==========================================

CONFIGS=(
    "false:none"
    "true:cores"
    "true:threads"
)

# ==========================================
# CSV Header
# ==========================================

echo "PROC_BIND,PLACES,TiempoMandelbrot(s),TiempoConvolucion(s)" > $OUTPUT

printf "\n"
printf "====================================================\n"
printf " OpenMP Affinity Benchmark\n"
printf "====================================================\n\n"

printf "%-12s %-12s %-20s %-20s\n" \
       "PROC_BIND" \
       "PLACES" \
       "Mandelbrot(s)" \
       "Convolution(s)"

printf "%-12s %-12s %-20s %-20s\n" \
       "----------" \
       "--------" \
       "--------------" \
       "----------------"

# ==========================================
# Número de threads
# ==========================================

export OMP_NUM_THREADS=$THREADS

# ==========================================
# Ejecutar benchmarks
# ==========================================

for cfg in "${CONFIGS[@]}"
do

    PROC_BIND=$(echo $cfg | cut -d':' -f1)
    PLACES=$(echo $cfg | cut -d':' -f2)

    export OMP_PROC_BIND=$PROC_BIND

    if [ "$PLACES" != "none" ]; then
        export OMP_PLACES=$PLACES
    else
        unset OMP_PLACES
    fi

    echo ""
    echo "Ejecutando:"
    echo "OMP_PROC_BIND=$OMP_PROC_BIND"
    echo "OMP_PLACES=$OMP_PLACES"

    # Ejecutar programa
    OUTPUT_RUN=$($EXEC)

    # Extraer tiempos
    MANDEL=$(echo "$OUTPUT_RUN" \
        | grep "Tiempo Mandelbrot" \
        | awk '{print $3}')

    CONV=$(echo "$OUTPUT_RUN" \
        | grep "Tiempo convolución" \
        | awk '{print $3}')

    # Imprimir tabla
    printf "%-12s %-12s %-20s %-20s\n" \
           "$PROC_BIND" \
           "$PLACES" \
           "$MANDEL" \
           "$CONV"

    # Guardar CSV
    echo "$PROC_BIND,$PLACES,$MANDEL,$CONV" \
        >> $OUTPUT

done

printf "\n"
printf "Resultados guardados en %s\n" $OUTPUT
printf "\n"
