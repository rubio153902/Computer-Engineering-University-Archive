# -*- coding: utf-8 -*-
"""
Created on Sun Apr  3 11:07:54 2025

@author: Javi
"""


import numpy as np
import random

# Funcion fitness, cuanto mayor el fitness mejor
# penaliza ataques en diagonal debido a que otros no son posibles
def Fitness(cromosomas):
    f = []
    for cromosoma in cromosomas:
        n = len(cromosoma)
        amenaza = 0
        for i in range(n):
            for j in range(i+1, n):
                if(np.abs(cromosoma[i]- cromosoma[j]) == np.abs(i-j)):
                    amenaza += 1       
        f.append(1/(1+amenaza))
    return f
            
# Seleccion de progenitores mediante ruleta
# los mejores cromosomas (mayor fitness) tienen mayor probabilidad de descender
def SelProgenitores(cromosomas):
    f = Fitness(cromosomas)
    ruleta = [fi/np.sum(f) for fi in f]

    intervalos = np.cumsum(ruleta)

    progenitores = []
    for k in cromosomas:
        aleat = np.random.rand()
        for i,intervalo in enumerate(intervalos):
            if aleat < intervalo:
                progenitores.append(i)
                break


    return [cromosomas[i] for i in progenitores] 

# se cogen los mejores entre cromosomas y descendientes manteniendo la cantidad de poblacion
def SelSupervivientes(cromosomas, nuevos):
  supervivientes = []
  for i in range(len(cromosomas)):
    supervivientes.append(cromosomas[i])
  for i in range(len(nuevos)):
    supervivientes.append(nuevos[i])

  num_supervivientes = len(supervivientes)//2
  mejores_poblacion = Fitness(supervivientes)
  
  indices_ordenados = np.argsort(mejores_poblacion)[::-1]

  resultado = []
  for i in range(num_supervivientes):
    resultado.append(supervivientes[indices_ordenados[i]])
  return resultado     
  



# =============================================================================
#   
# =============================================================================

# cambias dos valores aleatorios del cromosoma entre ellos
def MutacionIntercambio(cromosoma, prob_mut=0.1):
    cromosoma = cromosoma.copy()
    if np.random.rand() < prob_mut:
        pto1, pto2 = random.sample(range(len(cromosoma)), 2)
        # pto1 = 1
        # pto2 = 4
        cromosoma[pto1], cromosoma[pto2] = cromosoma[pto2], cromosoma[pto1]
    return cromosoma

# print(MutacionIntercambio([1,2,3,4,5,6,7,8,9],1))

# Entre dos puntos aleatorios inviertes el subsegmento
def MutacionInversion(cromosoma, prob_mut=0.1):
    cromosoma = cromosoma.copy()
    if np.random.rand() < prob_mut:
        pto1, pto2 = random.sample(range(len(cromosoma)), 2)
        # pto1 = 1
        # pto2 = 4
        cromosoma[pto1:pto2] = cromosoma[pto1:pto2][::-1]
        
    return cromosoma
# print(MutacionInversion([1,2,3,4,5,6,7,8,9],1))
# =============================================================================
# 
# =============================================================================

# cruzamiento pmx de la teoria.
def CruzamientoPMX(p1, p2, prob_cruz=0.9):
    n = len(p1)
    if np.random.rand() > prob_cruz:
        return p1.copy(), p2.copy()

    # Elegimos dos puntos de cruce aleatorios
    pto1, pto2 = sorted(random.sample(range(n), 2))
    # pto1 = 3
    # pto2 = 7
    # funcion pmx para no repetir codigo
    def pmx(padre1, padre2):
        hijo = [-1] * n

        hijo[pto1:pto2] = padre1[pto1:pto2]

        
        for i in range(pto1, pto2): # el algoritmo basta con recorrerlo entre puntos de interes
            if padre2[i] not in hijo: # si el valor entre los puntos no esta en el hijo puedo meterlo
                val = padre2[i]
                pos = i
                while hijo[pos] != -1: # si en esa posicion ya hay un valor seguir explorando hasta encontrar puntos vacios
                    pos = int(np.where(padre2 == padre1[pos])[0][0])
                hijo[pos] = val

        
        for i in range(n): # rellenar el resto del hijo
            if hijo[i] == -1:
                hijo[i] = padre2[i]

        return hijo

    hijo1 = pmx(p1, p2)
    hijo2 = pmx(p2, p1)

    return hijo1, hijo2
   
    
# =============================================================================
# h1, h2 = CruzamientoPMX(np.array([1,2,3,4,5,6,7,8,9]), np.array([9,3,7,8,2,6,5,1,4]), 1)
# print(len(np.unique(h1)), len(np.unique(h2)))
# print(h1, h2)
# =============================================================================
# cruzamiento orden de la teoria.
def CruzamientoORDEN(p1, p2, prob_cruz=0.9):
    n = len(p1)
    if np.random.rand() > prob_cruz:
        return p1.copy(), p2.copy()

    # Elegimos dos puntos de cruce aleatorios
    pto1, pto2 = sorted(random.sample(range(n), 2))
    # pto1 = 3
    # pto2 = 7
    # funcion orden para no repetir codigo
    def orden(padre1, padre2):
        hijo = [-1] * n

        hijo[pto1:pto2] = padre1[pto1:pto2]

        idx_h = pto2
        for i in range(n): # ahora recorremos todo el cromosoma
            idx = (pto2 + i) % n # calculamos el desplazamiento para empezar desde el segundo punto
            if padre2[idx] not in hijo: # si el valor no esta en el hijo lo podemos meter
                val = padre2[idx]
                hijo[idx_h] = val
                idx_h = (idx_h + 1) % n # hay veces que el valor del hijo esta y entonces no pueden usar el mismo indice

        return hijo

    hijo1 = orden(p1, p2)
    
    hijo2 = orden(p2, p1)

    return hijo1, hijo2


# =============================================================================
# h1, h2 = CruzamientoORDEN(np.array([1,2,3,4,5,6,7,8,9]), np.array([9,3,7,8,2,6,5,1,4]), 1)
# print(len(np.unique(h1)), len(np.unique(h2)))
# print(h1, h2)
# =============================================================================


# =============================================================================
#         
# =============================================================================
    







# i es la fila cromosoma[i] columna 
# funcion principal
def GeneticoReinas(poblacion, Cruzamiento, Mutacion, prob_cruz = 0.95, prob_mut = 0.01, n = 4, num_iteraciones = 30000):
    supervivientes = poblacion.copy()
    iter = 0
    while iter < num_iteraciones:
        
        poblacion = supervivientes.copy()
        # Seleccion de progenitores
        progenitores = SelProgenitores(poblacion)
        ## Cruzamiento
        nuevos = []
        for i in range(0,len(progenitores)-1,2):
            nuevo1,nuevo2 = Cruzamiento(progenitores[i],progenitores[i+1],prob_cruz)
            
            nuevos.append(nuevo1)
            nuevos.append(nuevo2)
        # Mutacion
        for i in range(len(nuevos)):
            nuevos[i] = Mutacion(nuevos[i],prob_mut)
            
        ## Seleccion de supervivientes
        supervivientes = SelSupervivientes(poblacion,nuevos)
        fitness_final = Fitness(supervivientes)
        if(np.max(fitness_final) == 1):
            print(f"solucion encontrada en la iteracion {iter}")
            break
        iter += 1
    return np.max(fitness_final), fitness_final, supervivientes, iter

# =============================================================================
#              
# =============================================================================
prob_cruz = 0.95
prob_mut = 0.4
num_poblacion = 10
n = 10
num_iteraciones = 9000 
# generacion de la primera poblacion de manera aleatoria
poblacion = [np.random.permutation(n) for i in range(num_poblacion)]

# CruzamientoPMX
# CruzamientoORDEN
# MutacionInversion
# MutacionIntercambio
MejorFitness, fitness_final, supervivientes, iter = GeneticoReinas(poblacion, 
                                                                   CruzamientoORDEN, 
                                                                   MutacionIntercambio,
                                                                   prob_cruz,
                                                                   prob_mut, 
                                                                   n, 
                                                                   num_iteraciones)

print(f"Fitness: {MejorFitness}")
print(supervivientes[np.argmax(fitness_final)])
