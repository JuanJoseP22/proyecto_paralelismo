#!/bin/bash

# ==========================================
# Benchmark OpenMP Schedulers
# Mandelbrot
# ==========================================

EXEC=./mandelbrot_openmp

THREADS=8

OUTPUT=benchmark_results.csv

# Schedulers y chunks a probar
SCHEDULES=(
    "static"
    "dynamic,1"
    "dynamic,4"
    "dynamic,8"
    "dynamic,16"
    "dynamic,32"
    "dynamic,64"
    "guided,1"
    "guided,4"
    "guided,8"
    "guided,16"
    "guided,32"
    "guided,64"
)

# ==========================================
# Encabezado CSV
# ==========================================

echo "Scheduler,Chunk,Tiempo(s)" > $OUTPUT

printf "\n"
printf "=============================================\n"
printf " Benchmark OpenMP Mandelbrot\n"
printf "=============================================\n\n"

printf "%-15s %-10s %-12s\n" \
       "Scheduler" "Chunk" "Tiempo(s)"

printf "%-15s %-10s %-12s\n" \
       "---------" "-----" "----------"

# ==========================================
# Ejecutar benchmarks
# ==========================================

export OMP_NUM_THREADS=$THREADS

for sched in "${SCHEDULES[@]}"
do

    export OMP_SCHEDULE=$sched

    # Separar nombre y chunk
    if [[ "$sched" == *","* ]]; then
        scheduler=$(echo $sched | cut -d',' -f1)
        chunk=$(echo $sched | cut -d',' -f2)
    else
        scheduler=$sched
        chunk="default"
    fi

    echo "Ejecutando $sched ..."

    # Capturar tiempo
    time_output=$($EXEC | grep "Tiempo Mandelbrot")

    # Extraer número
    time_sec=$(echo $time_output | awk '{print $3}')

    # Imprimir tabla terminal
    printf "%-15s %-10s %-12s\n" \
           "$scheduler" "$chunk" "$time_sec"

    # Guardar CSV
    echo "$scheduler,$chunk,$time_sec" >> $OUTPUT

done

printf "\nResultados guardados en: %s\n" $OUTPUT
