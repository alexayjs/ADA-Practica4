#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int particionar(int arr[], int izq, int der) {
    int pivote = arr[der];
    int i = izq - 1;
    
    for (int j = izq; j < der; j++) {
        if (arr[j] <= pivote) {
            i++;
            intercambiar(&arr[i], &arr[j]);
        }
    }
    
    intercambiar(&arr[i + 1], &arr[der]);
    return i + 1;
}

int quick_select(int arr[], int k, int izq, int der) {
    if (izq == der) {
        return arr[izq];
    }
    
    int pos = particionar(arr, izq, der);
    
    if (k == pos) {
        return arr[pos];
    } else if (k < pos) {
        return quick_select(arr, k, izq, pos - 1);
    } else {
        return quick_select(arr, k, pos + 1, der);
    }
}

int main() {
    srand(time(NULL));
    
    // CONFIGURACION
    int tamanio = 10;
    int k_elemento = 8;
    
    // Generar arreglo aleatorio
    int *arreglo = (int *)malloc(tamanio * sizeof(int));
    for (int i = 0; i < tamanio; i++) {
        arreglo[i] = rand() % 100 + 1;
    }

    for (int i = 0; i < tamanio; i++) {
    printf("%d ", arreglo[i]);
    }
    printf("\n");
    
    // Medir tiempo
    clock_t inicio = clock();
    int resultado = quick_select(arreglo, k_elemento - 1, 0, tamanio - 1);
    clock_t fin = clock();
    
    double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;
    
    printf("Tam del arreglo: %d\n", tamanio);
    printf("Buscando elemento en posicion: %d\n", k_elemento);
    printf("Resultado: %d\n", resultado);
    printf("Tiempo: %.6f segundos\n", tiempo);
    
    free(arreglo);
    return 0;
}