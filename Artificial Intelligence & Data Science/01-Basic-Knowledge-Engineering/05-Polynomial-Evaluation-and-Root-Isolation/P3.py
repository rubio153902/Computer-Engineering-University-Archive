# -*- coding: utf-8 -*-
"""
Created on Mon Mar 24 10:54:24 2025

@author: Javi
"""


import numpy as np
from sympy import *
x = Symbol('x')

def Horner_recursivo(P,x_0,Q): 
  if(degree(P) < 2):
     return P
  else:
    b = []
    b.append(P.subs(x,x_0)) #Agrego b_0
    b.append(P.coeff(x,degree(P))) #Obtengo el coeficiente de mayor grado
    for i in range(1,degree(P)):
        b.append(P.coeff(x,degree(P)-i) + b[-1]*x_0) #Añado la a correspondiente al anterior b
    
    polinomio = Poly(b[1:], x)
    polinomio = polinomio.as_expr()
    Q.append(Horner_recursivo(polinomio,x_0,Q))

    return Q

def Horner(P, x_0):
    x = symbols('x')
    coeficientes = Poly(P, x).all_coeffs()  
    n = len(coeficientes) - 1  
    b = [coeficientes[0]]  

    for i in range(1, n + 1):
        b.append(coeficientes[i] + b[-1] * x_0)  

    return b[:-1] 


x = symbols('x')
P = 5*x**3 + 7*x**2 + 2*x + 3
x_0 = 0 

Q = Horner(P, x_0)
print("Coeficientes del polinomio reducido:", Q)


polinomio = Poly(Q, x)
polinomio = polinomio.as_expr()
print("Polinomio reducido:", polinomio)


x_0 = 3
Q = Horner(P,x_0)
Q = Horner(P, x_0)
print("Coeficientes del polinomio reducido:", Q)
    
polinomio = Poly(Q, x)
polinomio = polinomio.as_expr()
print("Polinomio reducido:", polinomio)

def SturmSec(P):
    x = symbols('x')
    Ps = [P, diff(P, x)] 
    while degree(Ps[-1]) > 0:
        resto = Poly(Ps[-2].rem(Ps[-1]), x)
        Ps.append(-resto)  
    
    return [np.array(Poly(p, x).all_coeffs(), dtype=np.float64) for p in Ps]


x = symbols('x')
P = Poly(5*x**3 + 7*x**2 + 2*x + 3, x)


Q_0 = Horner(P, 0)
Q_3 = Horner(P, 3)

print("Cociente Q(x) usando Horner con x_0=0:", Q_0)
print("Cociente Q(x) usando Horner con x_0=3:", Q_3)

sturm_sequence = SturmSec(P)
print("Secuencia de Sturm:")
for poly in sturm_sequence:
    print(poly)


def cambio_signo(f_values):
        cambio = 0
        for i in range(1, len(f_values)):
            if np.sign(f_values[i]) != np.sign(f_values[i-1]):
                cambio += 1
        return cambio
    
    
def PosNegRaices(P):
    polinomios = SturmSec(P)
    
    x1 = 10**-5
    x2 = 10**5

    f_x1 = [np.polyval(p, x1) for p in polinomios] 
    f_x2 = [np.polyval(p, x2) for p in polinomios] 

    pos = cambio_signo(f_x1) - cambio_signo(f_x2)
    
    f_x1 = [np.polyval(p, -x1) for p in polinomios] 
    f_x2 = [np.polyval(p, -x2) for p in polinomios] 
    neg = cambio_signo(f_x2) - cambio_signo(f_x1)
    
    return pos, neg

x = symbols('x')
P =  Poly(5*x**3 + 7*x**2 + 2*x + 3, x)

pos, neg = PosNegRaices(P)
print("Número de raíces positivas:", pos)
print("Número de raíces negativas:", neg)

def PosNegInt(P, x1, x2):
    polinomios = SturmSec(P)
    
    f_x1 = [np.polyval(p, x1) for p in polinomios] 
    f_x2 = [np.polyval(p, x2) for p in polinomios] 

    pos = cambio_signo(f_x1) - cambio_signo(f_x2)
    
    return pos

def SturmIntervalos(P, interval_min, interval_max):
    intervals = []
    numRaices = PosNegInt(P, interval_min, interval_max)
    if(numRaices == 1):  # Caso trivial
        intervals.append((interval_min, interval_max))
        return intervals
    
    # Genero todos los posibles intervalos
    posiblesIntervalos = np.arange(interval_min, interval_max + 1, 0.1)
    i = 0
    intervalosNecesarios = numRaices
    
    # Evitar el error de índice fuera de rango
    while intervalosNecesarios > 0 and i < len(posiblesIntervalos) - 1: 
        numRaices = PosNegInt(P, posiblesIntervalos[i], posiblesIntervalos[i+1])
        if(numRaices == 1):  # He encontrado un intervalo con una única raíz
            intervals.append((posiblesIntervalos[i], posiblesIntervalos[i+1]))
            intervalosNecesarios -= 1 
        i += 1
    
    return intervals




P = Poly(x**3 + 4*x**2 -7, x)
P = Poly(x**6 - 9.5*x**5 + 18*x**4 + 33.5*x**3 - 97*x**2 + 18*x +36, x)
intervals = SturmIntervalos(P,-10,10)
print("Los intervalos son: ")
print(intervals)


print("FORM")
Form = Poly(x**6 - 34 * x**5 + 471 * x**4 - 3388 * x**3 + 13279 * x**2 -26754*x + 21609, x)

sturm_sequence = SturmSec(Form)
print("Secuencia de Sturm:")
for poly in sturm_sequence:
    print(poly)

print("Numero de raices: ", PosNegInt(Form, -10, 10))



print()
coefs = [1, -34, 471, -3388, 13279, -26754, 21609]
print("Raices form: ", np.roots(coefs))
print(np.isreal(np.roots(coefs)))