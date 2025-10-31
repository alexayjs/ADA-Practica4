import time
import random
import math

def distancia(p1, p2):
    return math.sqrt((p1[0] - p2[0])**2 + (p1[1] - p2[1])**2)

def fuerza_bruta(puntos):
    min_dist = float('inf')
    par = None
    n = len(puntos)
    
    for i in range(n):
        for j in range(i + 1, n):
            d = distancia(puntos[i], puntos[j])
            if d < min_dist:
                min_dist = d
                par = (puntos[i], puntos[j])
    
    return par, min_dist

def franja_cercana(franja, d):
    min_dist = d
    par = None
    franja.sort(key=lambda p: p[1])
    
    for i in range(len(franja)):
        j = i + 1
        while j < len(franja) and (franja[j][1] - franja[i][1]) < min_dist:
            dist = distancia(franja[i], franja[j])
            if dist < min_dist:
                min_dist = dist
                par = (franja[i], franja[j])
            j += 1
    
    return par, min_dist

def puntos_cercanos_rec(puntos_x, puntos_y):
    n = len(puntos_x)
    
    if n <= 3:
        return fuerza_bruta(puntos_x)
    
    mitad = n // 2
    punto_medio = puntos_x[mitad]
    
    izq_y = [p for p in puntos_y if p[0] <= punto_medio[0]]
    der_y = [p for p in puntos_y if p[0] > punto_medio[0]]
    
    par_izq, dist_izq = puntos_cercanos_rec(puntos_x[:mitad], izq_y)
    par_der, dist_der = puntos_cercanos_rec(puntos_x[mitad:], der_y)
    
    d_min = min(dist_izq, dist_der)
    par_min = par_izq if dist_izq < dist_der else par_der
    
    franja = [p for p in puntos_y if abs(p[0] - punto_medio[0]) < d_min]
    
    par_franja, dist_franja = franja_cercana(franja, d_min)
    
    if dist_franja < d_min:
        return par_franja, dist_franja
    
    return par_min, d_min

def puntos_cercanos(puntos):
    puntos_x = sorted(puntos, key=lambda p: p[0])
    puntos_y = sorted(puntos, key=lambda p: p[1])
    return puntos_cercanos_rec(puntos_x, puntos_y)

# CONFIGURACION
cantidad_puntos = 100000

# Generar puntos aleatorios
puntos = [(random.uniform(0, 1000), random.uniform(0, 1000)) for _ in range(cantidad_puntos)]

# Medir tiempo
inicio = time.perf_counter()
par, distancia_min = puntos_cercanos(puntos)
fin = time.perf_counter()

print(f"Cantidad de puntos: {cantidad_puntos}")
print(f"Par más cercano:")
print(f"  Punto 1: ({par[0][0]:.2f}, {par[0][1]:.2f})")
print(f"  Punto 2: ({par[1][0]:.2f}, {par[1][1]:.2f})")
print(f"Distancia mínima: {distancia_min:.4f}")
print(f"Tiempo: {fin - inicio:.6f} segundos")