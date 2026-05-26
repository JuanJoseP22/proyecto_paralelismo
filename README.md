# Proyecto HPC con OpenMP

## Generación de Fractal Mandelbrot, Convolución 2D y Benchmarking Paralelo

---

# Descripción

Este proyecto implementa un pipeline de procesamiento de imágenes de alto rendimiento utilizando **C + OpenMP**.

El programa realiza tres tareas principales:

1. **Generación paralela del Conjunto de Mandelbrot** en ultra alta resolución.
2. **Aplicación de un filtro de convolución 2D** (Gaussian Blur).
3. **Cálculo paralelo de histogramas RGB** de la imagen final.

Además, el proyecto incluye:

* benchmarking multi-thread
* análisis de speedup
* afinidad de hilos (`OMP_PROC_BIND`, `OMP_PLACES`)
* experimentos de scheduling (`static`, `dynamic`, `guided`)
* vectorización SIMD
* análisis de overhead y Ley de Amdahl

---

# Tecnologías Utilizadas

* Lenguaje C
* OpenMP
* GCC
* SIMD / AVX2
* Python (matplotlib + pandas)
* Linux

---

# Compilación

```bash
gcc -O3 \
    -march=native \
    -fopenmp \
    -fopt-info-vec-all \
    code.c \
    -o mandelbrot_openmp \
    -lm
```

---

# Flags importantes

| Flag                 | Descripción                          |
| -------------------- | ------------------------------------ |
| `-O3`                | optimización agresiva                |
| `-march=native`      | habilita AVX/AVX2/SIMD del CPU       |
| `-fopenmp`           | activa OpenMP                        |
| `-fopt-info-vec-all` | muestra información de vectorización |

---

# Funcionalidades Implementadas

---

# 1. Generación Paralela de Mandelbrot

La imagen fractal se genera utilizando OpenMP:

```c
#pragma omp parallel for schedule(dynamic)
```

Se evaluaron distintos planificadores:

* static
* dynamic
* guided

---

# 2. Convolución 2D Paralela

Se aplica un filtro Gaussiano sobre la imagen:

[
I'(x,y)=\sum K(i,j)\cdot I(x-i,y-j)
]

I'(x,y)=\sum K(i,j)\cdot I(x-i,y-j)

---

# 3. Vectorización SIMD

Los bucles internos del filtro fueron vectorizados usando:

```c
#pragma omp simd reduction(+:r,g,b)
```

El compilador confirmó vectorización:

```text
optimized: loop vectorized using 32 byte vectors
```

Esto indica uso de:

[
AVX2\ 256\text{-bit}
]

AVX2\ 256\text{-bit}

---

# 4. Histograma RGB Paralelo

Se implementaron tres versiones:

| Método          | Técnica              |
| --------------- | -------------------- |
| `critical`      | exclusión mutua      |
| `atomic`        | operaciones atómicas |
| `private/local` | histogramas privados |

---

# Resultado esperado

La versión con variables privadas obtiene mejor rendimiento debido a:

* menor contención
* menor overhead
* reducción de sincronización
* mejor locality de caché

---

# 5. Afinidad de Hilos

Se evaluó el impacto de:

```bash
OMP_PROC_BIND
OMP_PLACES
```

Configuraciones probadas:

```bash
OMP_PROC_BIND=false
OMP_PROC_BIND=true + OMP_PLACES=cores
OMP_PROC_BIND=true + OMP_PLACES=threads
```

---

# Resultado observado

La mejor configuración fue:

```bash
OMP_PROC_BIND=true
OMP_PLACES=cores
```

porque mejora:

* locality L1/L2
* reutilización de caché
* estabilidad del scheduler

---

# 6. Benchmark Multi-thread

Se ejecutaron pruebas desde:

[
1 \rightarrow 8\ threads
]

1\rightarrow8\ threads

Midiendo:

* tiempo total
* Mandelbrot
* convolución
* speedup

---

# Speedup

El speedup se calcula como:

[
S(n)=\frac{T(1)}{T(n)}
]

S(n)=\frac{T(1)}{T(n)}

---

# Ley de Amdahl

Los resultados muestran saturación alrededor de 5 hilos, consistente con:

[
S(n)=\frac{1}{(1-p)+\frac{p}{n}}
]

S(n)=\frac{1}{(1-p)+\frac{p}{n}}

---

# Archivos del Proyecto

| Archivo                 | Descripción              |
| ----------------------- | ------------------------ |
| `code.c`                | implementación principal |
| `benchmark_threads.sh`  | benchmark 1–8 threads    |
| `benchmark_affinity.sh` | benchmark affinity       |
| `plot_benchmark.py`     | gráficas tiempo/speedup  |
| `plot_histogram.py`     | gráfica histograma RGB   |
| `histogram.csv`         | datos del histograma     |
| `threads_benchmark.csv` | resultados benchmark     |

---

# Ejecución

---

# Ejecutar programa

```bash
./mandelbrot_openmp
```

---

# Ejecutar benchmark threads

```bash
./benchmark_threads.sh
```

---

# Ejecutar benchmark affinity

```bash
./benchmark_affinity.sh
```

---

# Generar gráficas

```bash
python plot_benchmark.py
```

---

# Dependencias Python

```bash
pip install pandas matplotlib
```

---

# Resultados Esperados

* reducción del tiempo de ejecución con más hilos
* speedup sub-lineal
* saturación por Ley de Amdahl
* mejor rendimiento con `OMP_PLACES=cores`
* mejora por vectorización SIMD
* mejor rendimiento usando histogramas privados

---

# Conceptos HPC Aplicados

* OpenMP
* Thread-Level Parallelism
* SIMD / Data-Level Parallelism
* Scheduling
* Cache Locality
* False Sharing
* CPU Affinity
* Synchronization Overhead
* Amdahl’s Law
* Vectorization

---

# Autor

Proyecto académico de Programación Paralela / HPC utilizando OpenMP.
