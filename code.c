/*
 * Mandelbrot + Convolución Gaussiana
 * Versión paralela con OpenMP
 *
 * Compilación:
 *   gcc -O2 -fopenmp mandelbrot_openmp.c -o mandelbrot_openmp -lm
 *
 * Ejecución:
 *   ./mandelbrot_openmp
 *
 * Variables útiles:
 *   export OMP_NUM_THREADS=8
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define WIDTH  7680
#define HEIGHT 4320

#define MAX_ITER 1000

#define KERNEL_SIZE 15
#define SIGMA 5.0

typedef struct {
    unsigned char r, g, b;
} Pixel;

/* =========================================================
   Guardar imagen
   ========================================================= */
void save_ppm(const char *filename, Pixel *img,
              int width, int height) {

    FILE *fp = fopen(filename, "wb");

    if (!fp) {
        perror("Error al abrir archivo");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    fwrite(img, sizeof(Pixel), width * height, fp);

    fclose(fp);
}

/* =========================================================
   Mandelbrot Paralelo
   ========================================================= */
void generate_mandelbrot_parallel(Pixel *img,
                                  int width,
                                  int height) {

    double xmin = -2.5;
    double xmax =  1.0;
    double ymin = -1.0;
    double ymax =  1.0;

    /*
     * Paralelización:
     * Cada hilo procesa distintas filas.
     */

    #pragma omp parallel for schedule(runtime) //cargar scheduler desde variable de entorno
    for (int py = 0; py < height; py++) {

        for (int px = 0; px < width; px++) {

            double x0 =
                xmin + (xmax - xmin) * px / width;

            double y0 =
                ymin + (ymax - ymin) * py / height;

            double x = 0.0;
            double y = 0.0;

            int iter = 0;

            while ((x*x + y*y <= 4.0)
                    && (iter < MAX_ITER)) {

                double xtemp = x*x - y*y + x0;

                y = 2*x*y + y0;
                x = xtemp;

                iter++;
            }

            Pixel color;

            if (iter == MAX_ITER) {

                color.r = 0;
                color.g = 0;
                color.b = 0;

            } else {

                int c =
                    (int)(255.0 * iter / MAX_ITER);

                color.r = c;
                color.g = (c * 5) % 256;
                color.b = (c * 13) % 256;
            }

            img[py * width + px] = color;
        }
    }
}

/* =========================================================
   Kernel Gaussiano
   ========================================================= */
void create_gaussian_kernel(
        double kernel[KERNEL_SIZE][KERNEL_SIZE]) {

    int half = KERNEL_SIZE / 2;

    double sum = 0.0;

    for (int y = -half; y <= half; y++) {

        for (int x = -half; x <= half; x++) {

            double exponent =
                -(x*x + y*y) /
                (2.0 * SIGMA * SIGMA);

            double value =
                exp(exponent) /
                (2.0 * M_PI * SIGMA * SIGMA);

            kernel[y + half][x + half] = value;

            sum += value;
        }
    }

    /* Normalizar */
    for (int y = 0; y < KERNEL_SIZE; y++) {

        for (int x = 0; x < KERNEL_SIZE; x++) {

            kernel[y][x] /= sum;
        }
    }
}

/* =========================================================
   Convolución Paralela OpenMP
   ========================================================= */
void gaussian_blur_parallel(Pixel *input,
                            Pixel *output,
                            int width,
                            int height) {

    double kernel[KERNEL_SIZE][KERNEL_SIZE];

    create_gaussian_kernel(kernel);

    int half = KERNEL_SIZE / 2;

    /*
     * Paralelización:
     * Cada hilo procesa distintos píxeles.
     */

    #pragma omp parallel for schedule(dynamic)

    for (int y = 0; y < height; y++) {

        for (int x = 0; x < width; x++) {

            double r = 0.0;
            double g = 0.0;
            double b = 0.0;

            for (int ky = -half;
                 ky <= half;
                 ky++) {
            #pragma omp simd reduction(+:r,g,b)

                for (int kx = -half;
                     kx <= half;
                     kx++) {

                    int ix = x + kx;
                    int iy = y + ky;

                    /* Manejo de bordes */
                    if (ix < 0) ix = 0;
                    if (iy < 0) iy = 0;

                    if (ix >= width)
                        ix = width - 1;

                    if (iy >= height)
                        iy = height - 1;

                    double w =
                        kernel[ky + half]
                              [kx + half];

                    Pixel p =
                        input[iy * width + ix];

                    r += p.r * w;
                    g += p.g * w;
                    b += p.b * w;
                }
            }

            Pixel out;

            out.r = (unsigned char)r;
            out.g = (unsigned char)g;
            out.b = (unsigned char)b;

            output[y * width + x] = out;
        }
    }
}
/* =========================================================
   Histograma RGB + CSV
   ========================================================= */

void compute_histogram(Pixel *img,
                       int width,
                       int height) {

    int histR[256] = {0};
    int histG[256] = {0};
    int histB[256] = {0};

    #pragma omp parallel
    {
        int localR[256] = {0};
        int localG[256] = {0};
        int localB[256] = {0};

        #pragma omp for

        for (int i = 0; i < width * height; i++) {

            Pixel p = img[i];

            localR[p.r]++;
            localG[p.g]++;
            localB[p.b]++;
        }

        #pragma omp critical
        {
            for (int i = 0; i < 256; i++) {

                histR[i] += localR[i];
                histG[i] += localG[i];
                histB[i] += localB[i];
            }
        }
    }

    /*
     * Guardar CSV
     */

    FILE *fp = fopen("histogram.csv", "w");

    if (!fp) {
        perror("Error creando histogram.csv");
        return;
    }

    fprintf(fp, "value,R,G,B\n");

    for (int i = 0; i < 256; i++) {

        fprintf(fp,
                "%d,%d,%d,%d\n",
                i,
                histR[i],
                histG[i],
                histB[i]);
    }

    fclose(fp);

    printf("Histograma guardado en histogram.csv\n");
}
void histogram_atomic(Pixel *img,
                      int width,
                      int height) {

    int histR[256] = {0};

    #pragma omp parallel for

    for (int i = 0; i < width * height; i++) {

        Pixel p = img[i];

        #pragma omp atomic
        histR[p.r]++;
    }
}
void histogram_critical(Pixel *img,
                      int width,
                      int height) {

    int histR[256] = {0};

    #pragma omp parallel for

    for (int i = 0; i < width * height; i++) {

        Pixel p = img[i];

        #pragma omp critical
        histR[p.r]++;
    }
}
/* =========================================================
   MAIN
   ========================================================= */
int main() {

    printf("Hilos OpenMP disponibles: %d\n",
           omp_get_max_threads());

    Pixel *image =
        (Pixel*)malloc(sizeof(Pixel)
                       * WIDTH * HEIGHT);

    Pixel *blurred =
        (Pixel*)malloc(sizeof(Pixel)
                       * WIDTH * HEIGHT);

    if (!image || !blurred) {

        fprintf(stderr,
                "Error reservando memoria\n");

        return EXIT_FAILURE;
    }

    double start, end;

    /* =========================
       Mandelbrot
       ========================= */

    printf("Generando Mandelbrot...\n");

    start = omp_get_wtime();

    generate_mandelbrot_parallel(
        image,
        WIDTH,
        HEIGHT
    );

    end = omp_get_wtime();

    printf("Tiempo Mandelbrot: %.3f s\n",
           end - start);

    save_ppm("mandelbrot.ppm",
             image,
             WIDTH,
             HEIGHT);

    /* =========================
       Blur Gaussiano
       ========================= */

    printf("Aplicando convolución...\n");

    start = omp_get_wtime();

    gaussian_blur_parallel(
        image,
        blurred,
        WIDTH,
        HEIGHT
    );

    end = omp_get_wtime();

    printf("Tiempo convolución: %.3f s\n",
           end - start);

    save_ppm("mandelbrot_blur.ppm",
             blurred,
             WIDTH,
             HEIGHT);

    start = omp_get_wtime();
    
    compute_histogram(
    blurred,
    WIDTH,
    HEIGHT
    );

    end = omp_get_wtime();
    printf("Tiempo histograma variables locales: %.3f s\n",
           end - start);

    start = omp_get_wtime();
    
    histogram_atomic(
    blurred,
    WIDTH,
    HEIGHT
    );

    end = omp_get_wtime();
    printf("Tiempo histograma atomic: %.3f s\n",
           end - start);

    start = omp_get_wtime();
    
    histogram_critical(
    blurred,
    WIDTH,
    HEIGHT
    );

    end = omp_get_wtime();
    printf("Tiempo histograma critical: %.3f s\n",
           end - start);
    free(image);
    free(blurred);

    printf("Proceso terminado.\n");

    return 0;
}