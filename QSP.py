import time
import random

def particionar(arr, izq, der):
    pivote = arr[der]
    i = izq - 1
    
    for j in range(izq, der):
        if arr[j] <= pivote:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    
    arr[i + 1], arr[der] = arr[der], arr[i + 1]
    return i + 1

def quick_select(arr, k, izq, der):
    if izq == der:
        return arr[izq]
    
    pos = particionar(arr, izq, der)
    
    if k == pos:
        return arr[pos]
    elif k < pos:
        return quick_select(arr, k, izq, pos - 1)
    else:
        return quick_select(arr, k, pos + 1, der)

# CONFIGURACION
tamanio = 10
k_elemento = 5

# Generar arreglo aleatorio
arreglo = [random.randint(1, 100) for _ in range(tamanio)]
print(arreglo)

# Medir tiempo
inicio = time.perf_counter()
resultado = quick_select(arreglo.copy(), k_elemento - 1, 0, tamanio - 1)
fin = time.perf_counter()

print(f"Tamaño del arreglo: {tamanio}")
print(f"Buscando elemento en posicion: {k_elemento}")
print(f"Resultado: {resultado}")
print(f"Tiempo: {fin - inicio:.6f} segundos")