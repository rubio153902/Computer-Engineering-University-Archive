#!/usr/bin/env python
# coding: utf-8

# In[ ]:


import sys
import math
import copy
#Imprime tablero:
#for row in range(r):
#    for column in range(c):
#        print(tablero[row][column], end = ' ', file=sys.stderr, flush=True)
#    print("", file=sys.stderr, flush=True)




#           FUNCION esPosible COMUN A AMBAS PARTES
#esPosible comprueba que no haya pared y que se haya explorado el camino
def esPosible(accion, pos, tablero):
    if accion == "RIGHT" and pos[1] + 1 < len(tablero[0]):
        return tablero[pos[0]][pos[1] + 1] != '#' and tablero[pos[0]][pos[1] + 1] != '?' 
    
    elif accion == "DOWN" and pos[0] + 1 < len(tablero):
        return tablero[pos[0]+1][pos[1]] != '#' and tablero[pos[0]+1][pos[1]] != '?'
    
    elif accion == "LEFT" and pos[1] - 1 >= 0:
        return tablero[pos[0]][pos[1] - 1] != '#' and tablero[pos[0]][pos[1] - 1] != '?'

    elif accion == "UP" and pos[0] - 1 >= 0:
        return tablero[pos[0]-1][pos[1]] != '#' and tablero[pos[0]-1][pos[1]] != '?'
    else:
        return False


#           FUNCIONES PRIMERA PARTE

#Comprueba si una posicion tras aplicarle una accion es una posicion que se encuentra en la lista he_estado
def heEstado(he_estado, pos, accion):
    copia_pos = copy.deepcopy(pos)
    if accion == "RIGHT":
        copia_pos[1] = copia_pos[1] + 1

    elif accion == "DOWN":
        copia_pos[0] = copia_pos[0] + 1

    elif accion == "LEFT":
        copia_pos[1] = copia_pos[1] - 1

    elif accion == "UP":
        copia_pos[0] = copia_pos[0] - 1

    for posiciones in he_estado:
        if posiciones == copia_pos:
            return True
    return False

#dado una lista con un camino elimina la posicion actual y va a la ultima posicion
def vuelta(camino_actual, pos):#devuelvo el stack sin la ultima posicion y con el movimiento para atras
    print("", file=sys.stderr, flush=True)
    Ultima_pos = camino_actual[len(camino_actual)-1]
    print(f"ULTIMA POS {Ultima_pos}, pos {pos}", file=sys.stderr, flush=True)
    camino_actual.pop(len(camino_actual)-1)
    if pos[1] == Ultima_pos[1] - 1:
        return "RIGHT"

    elif pos[0] == Ultima_pos[0] - 1:
        return "DOWN"
    
    elif pos[1] == Ultima_pos[1] + 1:
        return "LEFT"
    
    elif pos[0] == Ultima_pos[0] + 1:
        return "UP"
    
#Funcion muy basica para resolver un laberinto, segun una lista de acciones aplica la que se le sea posible
# si llegua a un punto sin camino volvera paso a paso hasta poder mover hacia otro lugar
# para ello se llevan dos arrays uno con la lista de posiciones visitadas y otra con el camino para poder volver por el
def Ida_BuscaC(r,c):
    tablero = []
    kr, kc = [int(i) for i in input().split()]
    for i in range(r):
        row = input()  # C of the characters in '#.TC?' (i.e. one line of the ASCII maze).
        tablero.append(row)
    
    he_estado = [] #Visitado
    camino_actual = [] #Lifo
    while(tablero[kr][kc] != 'C'):
        sonPosibles = 0
        print(f"He estado {he_estado} ", file=sys.stderr, flush=True)
        he_estado.append([kr, kc])
        for i in range(4):
            if(esPosible(listaacciones[i], [kr,kc], tablero) and not heEstado(he_estado, [kr,kc], listaacciones[i])):
                sonPosibles += 1
                print(listaacciones[i])
                camino_actual.append([kr, kc])
                
                break
                    
        if sonPosibles == 0:#no hay camino
            accion_vuelta = vuelta(camino_actual, [kr,kc])
            print(accion_vuelta)
            #print(f"ESTOY VUELVE {kr}, {kc} ", file=sys.stderr, flush=True)
        tablero = []
        kr, kc = [int(i) for i in input().split()]
        for i in range(r):
            row = input()  # C of the characters in '#.TC?' (i.e. one line of the ASCII maze).
            tablero.append(row) 
    return kr, kc, tablero





#FUNCIONES SEGUNDA PARTE A*

# Nodo que lleva la posicion actual y el camino hasta llegar a ella, con el coste y la heuristica ademas de ch(coste + heuristica).
class nodoAsTar:
    def __init__(self, estado, camino):
        self.estado = estado
        self.camino = camino #escrito ["RIGHT","RIGHT", "UP", "UP", "LEFT"] por ejemplo
        self.coste = len(camino)
        self.heuristica = 0
        self.ch = self.coste + self.heuristica
    def set_heuristica(self, heuristica):
        self.heuristica = heuristica
        self.ch = self.coste + self.heuristica
    def actualiza_coste(self):
        self.coste = len(self.camino)


def esFinal(estado, estado_final):
    return estado == estado_final


#Simula la forma en la que se crean los sucesores a partir de una accion    
def aplica(accion, nodo):
    nuevonodo = copy.deepcopy(nodo)
    nuevonodo.camino.append(accion)
    if accion == "RIGHT":
        nuevonodo.estado[1] = nuevonodo.estado[1] + 1

    elif accion == "DOWN":
        nuevonodo.estado[0] = nuevonodo.estado[0] + 1

    elif accion == "LEFT":
        nuevonodo.estado[1] = nuevonodo.estado[1] - 1

    elif accion == "UP":
        nuevonodo.estado[0] = nuevonodo.estado[0] - 1
    return nuevonodo

#Busca el estado final a la vuelta, que es la posicion del tablero donde este la 'T'
def BuscaT(tablero):
    for i in range(len(tablero)):
        for j in range(len(tablero[0])):
            if tablero[i][j] == 'T':
                return [i,j]
    return [-1,-1]

#Comprueba si el estado esta y tenga menor coste del que quiere entrar a sucesores
def estaenAstar(matriz, nodo):
    for numero in matriz:
        if ((nodo.estado == numero.estado and numero.coste <= nodo.coste)):
            return True
    return False

#Una funcion de heuristica muy facil para un laberinto es el camino de manhattan
def heuristica(estado, est_final):
    return abs(estado[0] - est_final[0]) + abs(estado[1] - est_final[1])

#Busqueda de A* desde una posicion dada (kr,kc) en un tablero y devuelve el camino mas corto a seguir
def aStarRick(kr, kc, tablero):
    estado_inicial = [kr, kc]
    inicial = nodoAsTar(estado_inicial, [])
    estado_final = BuscaT(tablero)
    abiertos = []
    abiertos.append(inicial)
    cerrados = [] 

    # Busqueda A*
    sucesor = inicial
    cont = 0
    while(len(abiertos) > 0):
        IndMin = abiertos.index(min(abiertos, key = lambda item: item.ch))
        actual = abiertos[IndMin]
        #print(f"Actual.estado es {actual.estado}")
        cerrados.append(actual)
        abiertos.pop(IndMin)
        cont += 1
        if esFinal(actual.estado, estado_final):
            break
        else:
            nuevos_sucesores = []
            for accion in listaacciones:
                if esPosible(accion,actual.estado, tablero):
                    sucesor = aplica(accion,actual)
                    sucesor.actualiza_coste()
                    sucesor.set_heuristica(heuristica(sucesor.estado, estado_final))
                    if not(estaenAstar(abiertos, sucesor)) and not(estaenAstar(cerrados, sucesor)):
                        nuevos_sucesores.append(sucesor)
            abiertos.extend(nuevos_sucesores)
    return actual.camino














#                                                            PROGRAMA PRINCIPAL


# r: number of rows.
# c: number of columns.
# a: number of rounds between the time the alarm countdown is activated and the time the alarm goes off.
r, c, a = [int(i) for i in input().split()]
listaacciones = ["RIGHT", "LEFT", "DOWN", "UP"] 
# game loop
while True:

    #partePrimera
    kr, kc, tablero = Ida_BuscaC(r, c)
       
    #SEGUNDA PARTE
    Camino_A_Seguir= aStarRick(kr, kc, tablero)
            
    for pasito in Camino_A_Seguir:
        print(pasito)
        tablero = []
        kr, kc = [int(i) for i in input().split()]
        for i in range(r):
            row = input()  # C of the characters in '#.TC?' (i.e. one line of the ASCII maze).
            tablero.append(row)

    

