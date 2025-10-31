#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>

typedef struct {
    double x, y;
} Punto;

typedef struct {
    Punto p1, p2;
    double dist;
} Par;

double distancia(Punto p1, Punto p2) {
    // Evita comparar un punto consigo mismo
    if (p1.x == p2.x && p1.y == p2.y)
        return DBL_MAX;

    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

int comparar_x(const void *a, const void *b) {
    Punto *p1 = (Punto *)a;
    Punto *p2 = (Punto *)b;
    if (p1->x < p2->x) return -1;
    if (p1->x > p2->x) return 1;
    return 0;
}

int comparar_y(const void *a, const void *b) {
    Punto *p1 = (Punto *)a;
    Punto *p2 = (Punto *)b;
    if (p1->y < p2->y) return -1;
    if (p1->y > p2->y) return 1;
    return 0;
}

double min_double(double a, double b) {
    return (a < b) ? a : b;
}

Par fuerza_bruta(Punto puntos[], int n) {
    Par resultado;
    resultado.dist = DBL_MAX;
    resultado.p1.x = 0;
    resultado.p1.y = 0;
    resultado.p2.x = 0;
    resultado.p2.y = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double d = distancia(puntos[i], puntos[j]);
            if (d < resultado.dist) {
                resultado.dist = d;
                resultado.p1 = puntos[i];
                resultado.p2 = puntos[j];
            }
        }
    }

    return resultado;
}

Par franja_cercana(Punto franja[], int tam, double d, Par mejor_actual) {
    Par resultado = mejor_actual;

    qsort(franja, tam, sizeof(Punto), comparar_y);

    for (int i = 0; i < tam; i++) {
        int j = i + 1;
        while (j < tam && (franja[j].y - franja[i].y) < resultado.dist) {
            double dist = distancia(franja[i], franja[j]);
            if (dist < resultado.dist) {
                resultado.dist = dist;
                resultado.p1 = franja[i];
                resultado.p2 = franja[j];
            }
            j++;
        }
    }

    return resultado;
}

Par puntos_cercanos_rec(Punto puntos_x[], Punto puntos_y[], int n) {
    if (n <= 3) {
        return fuerza_bruta(puntos_x, n);
    }

    int mitad = n / 2;
    Punto punto_medio = puntos_x[mitad];

    Punto *izq_y = (Punto *)malloc(n * sizeof(Punto));
    Punto *der_y = (Punto *)malloc(n * sizeof(Punto));

    int li = 0, ld = 0;
    for (int i = 0; i < n; i++) {
        if (puntos_y[i].x <= punto_medio.x) {
            izq_y[li++] = puntos_y[i];
        } else {
            der_y[ld++] = puntos_y[i];
        }
    }

    Par par_izq = puntos_cercanos_rec(puntos_x, izq_y, mitad);
    Par par_der = puntos_cercanos_rec(puntos_x + mitad, der_y, n - mitad);

    free(izq_y);
    free(der_y);

    Par par_min = (par_izq.dist < par_der.dist) ? par_izq : par_der;
    double d_min = par_min.dist;

    Punto *franja = (Punto *)malloc(n * sizeof(Punto));
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(puntos_y[i].x - punto_medio.x) < d_min) {
            franja[j++] = puntos_y[i];
        }
    }

    Par resultado = franja_cercana(franja, j, d_min, par_min);
    free(franja);

    return resultado;
}

Par puntos_cercanos(Punto puntos[], int n) {
    Punto *puntos_x = (Punto *)malloc(n * sizeof(Punto));
    Punto *puntos_y = (Punto *)malloc(n * sizeof(Punto));

    for (int i = 0; i < n; i++) {
        puntos_x[i] = puntos[i];
        puntos_y[i] = puntos[i];
    }

    qsort(puntos_x, n, sizeof(Punto), comparar_x);
    qsort(puntos_y, n, sizeof(Punto), comparar_y);

    Par resultado = puntos_cercanos_rec(puntos_x, puntos_y, n);

    free(puntos_x);
    free(puntos_y);

    return resultado;
}

int main() {
    srand(time(NULL));

    // CONFIGURACION
    int cantidad_puntos = 100000;

    printf("Generando %d puntos...\n", cantidad_puntos);

    // Generar puntos aleatorios
    Punto *puntos = (Punto *)malloc(cantidad_puntos * sizeof(Punto));
    for (int i = 0; i < cantidad_puntos; i++) {
        puntos[i].x = ((double)rand() / RAND_MAX) * 1000.0;
        puntos[i].y = ((double)rand() / RAND_MAX) * 1000.0;
    }

    printf("Buscando par mas cercano...\n");

    // Medir tiempo
    clock_t inicio = clock();
    Par resultado = puntos_cercanos(puntos, cantidad_puntos);
    clock_t fin = clock();

    double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;

    printf("\nCantidad de puntos: %d\n", cantidad_puntos);
    printf("Par mas cercano:\n");
    printf("  Punto 1: (%.4f, %.4f)\n", resultado.p1.x, resultado.p1.y);
    printf("  Punto 2: (%.4f, %.4f)\n", resultado.p2.x, resultado.p2.y);
    printf("Distancia minima: %.6f\n", resultado.dist);
    printf("Tiempo: %.6f segundos\n", tiempo);

    free(puntos);
    return 0;
}
