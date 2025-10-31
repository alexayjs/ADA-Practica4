#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long merge_count(int arr[], int temp[], int izq, int mitad, int der) {
    int i = izq;
    int j = mitad + 1;
    int k = izq;
    long long inversiones = 0;
    
    while (i <= mitad && j <= der) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            inversiones += (mitad - i + 1);
        }
    }
    
    while (i <= mitad) {
        temp[k++] = arr[i++];
    }
    
    while (j <= der) {
        temp[k++] = arr[j++];
    }
    
    for (i = izq; i <= der; i++) {
        arr[i] = temp[i];
    }
    
    return inversiones;
}

long long contar_inversiones_rec(int arr[], int temp[], int izq, int der) {
    long long inversiones = 0;
    
    if (der > izq) {
        int mitad = (izq + der) / 2;
        
        inversiones += contar_inversiones_rec(arr, temp, izq, mitad);
        inversiones += contar_inversiones_rec(arr, temp, mitad + 1, der);
        inversiones += merge_count(arr, temp, izq, mitad, der);
    }
    
    return inversiones;
}

long long contar_inversiones(int arr[], int tamanio) {
    int *temp = (int *)malloc(tamanio * sizeof(int));
    long long inversiones = contar_inversiones_rec(arr, temp, 0, tamanio - 1);
    free(temp);
    return inversiones;
}

int main() {
    srand(time(NULL));
    
    // CONFIGURACION
    int tamanio = 10;
    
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
    long long inversiones = contar_inversiones(arreglo, tamanio);
    clock_t fin = clock();
    
    double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;
    
    printf("Tam del arreglo: %d\n", tamanio);
    printf("Numero de inversiones: %lld\n", inversiones);
    printf("Tiempo: %.6f segundos\n", tiempo);
    
    free(arreglo);
    return 0;
}