# -*- coding: utf-8 -*-
"""
Created on Thu Mar 27 12:31:54 2025

@author: Javi
"""

from sklearn.metrics import mean_squared_error

import numpy as np

np.random.seed(12345)

A = np.array([[0,1,0,1,1,0],
            [1,0,1,0,1,0],
            [0,1,0,1,0,0],
            [0,0,1,0,1,1],
            [1,1,0,1,0,0],
            [0,0,0,1,0,0]])


def Fitness(A, poblacion):
    f = []
    I = np.identity(len(A))
    for i,individuo in enumerate(poblacion):
        Inv_prim = np.dot(individuo,A)
        distancia = np.round(1/(mean_squared_error(Inv_prim, I)+1),5)
        f.append(distancia)
    return f




def SelProgenitores(poblacion,A):
    f = Fitness(A,poblacion)
    ruleta = []
    ruleta.append([fi/np.sum(f) for fi in f])

    intervalos = np.cumsum(ruleta)

    progenitores = []
    for k in range(len(poblacion)):
        aleat = np.random.rand()
        for i,intervalo in enumerate(intervalos):
            if aleat < intervalo:
                progenitores.append(i)
                break


    return [poblacion[i] for i in progenitores]


def Cruzamiento(cromosoma1, cromosoma2, prob_cruz):
    numero_aleatorio = np.random.rand()
    if numero_aleatorio > prob_cruz:
        return cromosoma1,cromosoma2
    
    m,n = cromosoma1.shape
    cromosoma1 = cromosoma1.flatten()
    cromosoma2 = cromosoma2.flatten()

    numero_aleatorio = np.random.randint(0,len(cromosoma1))
    nuevo_cromosoma1 = np.concatenate((cromosoma1[0:numero_aleatorio],cromosoma2[numero_aleatorio:])).reshape(m,n)
    nuevo_cromosoma2 = np.concatenate((cromosoma2[0:numero_aleatorio],cromosoma1[numero_aleatorio:])).reshape(m,n)
    return nuevo_cromosoma1,nuevo_cromosoma2
    
def Mutacion(cromosoma, prob_mut):
    cromosoma = cromosoma.copy()
    for i in range(len(cromosoma)):
        for j in range(len(cromosoma[0])):
            numero_aleatorio = np.random.rand()
            if (numero_aleatorio < prob_mut):
                numero_aleatorio_2 = np.random.randint(-1,3)
                cromosoma[i,j] = numero_aleatorio_2
    return cromosoma

def SelSupervivientes(poblacion, nuevos):
  supervivientes = []
  for i in range(len(poblacion)):
    supervivientes.append(poblacion[i])
  for i in range(len(nuevos)):
    supervivientes.append(nuevos[i])

  num_supervivientes = len(supervivientes)//2
  mejores_poblacion = Fitness(A,supervivientes)
  indices_ordenados = np.argsort(mejores_poblacion)[::-1]

  resultado = []
  for i in range(num_supervivientes):
    resultado.append(supervivientes[indices_ordenados[i]])
  return resultado




# =============================================================================

# =============================================================================
prob_cruz = 0.95
prob_mut = 0.01

num_iteraciones = 200


val_min, val_max = -1, 2
num_poblacion = 10
N = 6
poblacion = np.random.randint(low = val_min, 
                                  high = val_max+1, 
                                  size = (num_poblacion, N, N))

supervivientes = poblacion.copy()

for iter in range(num_iteraciones):
    poblacion = supervivientes.copy()
    # Seleccion de progenitores
    progenitores = SelProgenitores(poblacion,A)
    ## Cruzamiento
    nuevos = []
    for i in range(0,len(progenitores),2):
        nuevo1,nuevo2 = Cruzamiento(progenitores[i],progenitores[i+1],prob_cruz)
        nuevos.append(nuevo1)
        nuevos.append(nuevo2)
    # Mutacion
    for i in range(len(nuevos)):
        nuevos[i] = Mutacion(nuevos[i],prob_mut)
    ## Seleccion de supervivientes
    supervivientes = SelSupervivientes(poblacion,nuevos)

fitness_final = Fitness(A,supervivientes)
print("Matriz parecida a la inversa")
print(supervivientes[np.argmax(fitness_final)])
print("Valoracion")
print(np.linalg.norm(np.dot(supervivientes[np.argmax(fitness_final)],A) - np.identity(len(A))))
print("epa")
print(np.dot(supervivientes[np.argmax(fitness_final)],A))

