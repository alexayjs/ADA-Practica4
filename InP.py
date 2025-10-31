import time
import random

def merge_count(izq, der):
    resultado = []
    inversiones = 0
    i = 0
    j = 0
    
    while i < len(izq) and j < len(der):
        if izq[i] <= der[j]:
            resultado.append(izq[i])
            i += 1
        else:
            resultado.append(der[j])
            inversiones += len(izq) - i
            j += 1
    
    resultado.extend(izq[i:])
    resultado.extend(der[j:])
    
    return resultado, inversiones

def contar_inversiones(arr):
    if len(arr) <= 1:
        return arr, 0
    
    mitad = len(arr) // 2
    izq, inv_izq = contar_inversiones(arr[:mitad])
    der, inv_der = contar_inversiones(arr[mitad:])
    
    ordenado, inv_merge = merge_count(izq, der)
    
    total_inversiones = inv_izq + inv_der + inv_merge
    
    return ordenado, total_inversiones

# CONFIGURACION
tamanio = 10

# Generar arreglo aleatorio
arreglo = [random.randint(1, 100) for _ in range(tamanio)]

print(arreglo)

# Medir tiempo
inicio = time.perf_counter()
arreglo_ordenado, inversiones = contar_inversiones(arreglo)
fin = time.perf_counter()

print(f"Tamaño del arreglo: {tamanio}")
print(f"Número de inversiones: {inversiones}")
print(f"Tiempo: {fin - inicio:.6f} segundos")