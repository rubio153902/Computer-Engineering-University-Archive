# -*- coding: utf-8 -*-
"""
Created on Thu Feb 13 12:28:22 2025

@author: alumno
"""
import scipy.optimize as opt
import numpy as np
import matplotlib.pyplot as plt


P1 = np.array([1, -97, 640, -900]).astype("float64")
P2 = np.array([1, 3.8, -12.35, 5.1]).astype("float64")
P3 = np.array([16, 112, 312, 432, 297, 81]).astype("float64")
P4 = np.array([1, 1791, 50, -89550, 49, 87759]).astype("float64")
np.polyval(P1,2)

# =============================================================================
#  ctrl 4 comentar
#  ctrl 5 descomentar
# =============================================================================

# =============================================================================
# def f1(x):
#     return np.power(x, 3) - 97 * np.power(x,2) + 640 * x - 900
# 
# def f2(x):
#     return np.power(x, 3) + 3.8 * np.power(x,2) - 12.35 * x + 5.1
# 
# def f3(x):
#     return 16 * np.power(x, 5) + 112 * np.power(x, 4) + 312 * np.power(x, 3) + 432 * np.power(x,2) + 297 * x + 81
# 
# def f4(x):
#     return np.power(x, 5) + 1791 * np.power(x, 4) - 50 * np.power(x, 3) - 89550 * np.power(x,2) + 49 * x + 87759
# 
# a = 0
# b = 900
# 
# punto1 = opt.bisect(f1, a, b, xtol = 0.001)
# 
# punto2 = opt.bisect(f2, a, b, xtol = 0.001)
# 
# punto3 = opt.bisect(f3, a, b, xtol = 0.001)
# 
# punto4 = opt.bisect(f4, a, b, xtol = 0.001)
# 
# 
# print(f3(0.2))
# =============================================================================

#import time

def ejercicio1(f, x0 = 0, aumento = 1, max_iter = 100):
    a = x0
    b = x0 + aumento
    i = 0
    while i<max_iter:
        if((np.polyval(f,a) * np.polyval(f,b)) < 0):
            return biseccion(a, b, f, 0.001)
        a = a - aumento
        b = b + aumento
        i += 1
    print("no se ha encontrado un intervalo correcto con ese aumento")        
    return -1
    
def biseccion(a, b, f, tol):
    
    if((np.polyval(f,a) * np.polyval(f,b)) > 0):
        print("La funcion biseccion ha sido llamada sin valor f(x) = 0 en el intervalo")
        return -1
    m = (b+a)/2
    while((b-a)/2 >tol):
        m = (b+a)/2
        
        if(np.abs(np.polyval(f,m)) < tol):
            return m
        
        if((np.polyval(f,m) * np.polyval(f,a)) <= 0):
            b = m
            
        elif((np.polyval(f,m) * np.polyval(f,b)) < 0):
            a = m 
            
        #print(f"a: {a}, b: {b} m: {m}")
        #time.sleep(2)
    #print("raiz encontrada")
    return m

#prueba = ejercicio1(f = P4)
#print(f"Ej1-> {prueba}")

# =============================================================================
# • ¿Por qué crees que hemos impuesto que el polinomio sea de grado impar?
#     Hemos impuesto que el polinomio sea impar para que si o si exsista al menos una raiz real
#     
# • ¿En qué polinomios de grado par te funcionaría el programa? Detalla
# claramente todos los casos que crees que fallarían/funcionarían. Piensa
# como podrías modificar el programa para poder utilizarlo con polinomios
# de grado par (aunque no siempre encontraras una solución)
#     Creo que funcionarian aquellos casos donde siendo un polinomio de grado par, el termino independiente fuera de signo contrario al temino de mayor grado
#     por ejemplo x^2 no tiene raiz pero x^2 - 1 si encuentra  y -x^2 + 1 también
# =============================================================================

def ejercicio2(f, x0 = 0, aumento = 1, max_iter = 100):
    a = x0
    b = x0 + aumento
    i = 0
    while i<max_iter:
        if((f(a) * f(b)) < 0):
            print("Numero de iteraciones: ", i)
            print("Intervalo: ", [a,b])
            return biseccion2(a, b, f, 0.0001)
        a = a - aumento
        b = b + aumento
        i += 1
    print("no se ha encontrado un intervalo correcto con ese aumento")        
    return -1

def biseccion2(a, b, f, tol):
    
    if((f(a) * f(b)) > 0):
        print("La funcion biseccion ha sido llamada sin valor f(x) = 0 en el intervalo")
        return -1
    m = (b+a)/2
    while((b-a)/2 >tol):
        m = (b+a)/2
        
        if(np.abs(f(m)) < tol):
            #print("raiz encontrada")
            return m
        if((f(m) * f(a)) <= 0):
            b = m
            
        elif((f(m) * f(b)) < 0):
            a = m 
            
        #print(f"a: {a}, b: {b} m: {m}")
        #time.sleep(2)
    #print("raiz encontrada")
    return m, 

def f5(x):
    return (np.exp(-x) - 1)
def f6(x):
    return np.cos(x) - x/5

def f7(x):
    if(x>0):
        return np.exp(-x) - np.log(x)
    else:
        return np.Infinity
def f8(x):
    return 5*np.sin((2*x)/(3*np.pi))

#print(ejercicio2(f5))
    
def muestraGrafica(f, a, b):
    x = np.linspace(a, b, 400)  
    y = f(x)  # Aplica la función f a cada valor de x
    
    plt.figure(figsize=(8, 6))
    plt.plot(x, y, label=f.__name__, color='b')
    plt.axhline(0, color='black', linewidth=0.5)
    plt.axvline(0, color='black', linewidth=0.5)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend()
    plt.title(f"Gráfica de {f.__name__}")
    plt.xlabel("x")
    plt.ylabel("f(x)")
    plt.show()

def muestraGrafica2(funcs):
    x = np.linspace(-2.5, 2.5, 400)
    num_funcs = len(funcs)
    fig, axes = plt.subplots(1, num_funcs, figsize=(6 * num_funcs, 6))
    
    if num_funcs == 1:
        axes = [axes]
    
    for ax, f in zip(axes, funcs):
        y = f(x)
        ax.plot(x, y, label=f.__name__, color='b')
        ax.axhline(0, color='black', linewidth=0.5)
        ax.axvline(0, color='black', linewidth=0.5)
        ax.grid(True, linestyle='--', alpha=0.6)
        ax.legend()
        ax.set_title(f"Gráfica de {f.__name__}")
        ax.set_xlabel("x")
        ax.set_ylabel("f(x)")
    
    plt.tight_layout()
    plt.show()
    

# =============================================================================
#     
# muestraGrafica2([f5, f6])
# muestraGrafica(f8, -100, 100)
# #muestraGrafica(f7, 1, 5)
# =============================================================================


def numRaices(intervalo, num_pasos, f):
    x = np.linspace(intervalo[0],intervalo[1], num_pasos) 
    ant = x[0]
    soluciones = []
    for i in x:
        if ((np.polyval(f, ant) * np.polyval(f, i)) < 0):
            soluciones.append([ant, i])
        ant = i
    return soluciones

def numRaices2(intervalo, num_pasos, f):
    x = np.linspace(intervalo[0],intervalo[1], num_pasos) 
    ant = x[0]
    soluciones = []
    for i in x:
        if ((f(ant) * f(i)) < 0):
            soluciones.append([ant, i])
        ant = i
    return soluciones

def sacaRaices(f, tol, intervalo, num_pasos):
    soluciones = numRaices(intervalo, num_pasos, f)  
    #print(f"las raices encontradas son: ")
    raices = []
    for intervalo in soluciones:
        raiz = biseccion(intervalo[0], intervalo[1], f, tol)
        raices.append(raiz)
        #print(raiz)
    return raices

def sacaRaices2(f, tol, intervalo, num_pasos):
    soluciones = numRaices2(intervalo, num_pasos, f)  
    #print(f"las raices encontradas son: ")
    raices = []
    for intervalo in soluciones:
        raiz = biseccion2(intervalo[0], intervalo[1], f, tol)
        raices.append(raiz)
        #print(raiz)
    return raices
        
      
#sacaRaices(f6, 0.001, [-25,25], 2000)       

# =============================================================================
# • ¿Crees que el programa halla todas las raíces de cualquier función? ¿En qué casos fallaría?
#        No, cuando el numero de pasos no es capaz de caer justo entre puntos que son de diferente signos o hace menos pasos que raices existentes en el intervelo, no encuentra todas
# • ¿Crees que el programa hallara todas las raíces en todas las funciones que cumplan que tienen
# distinto signos en los extremos del dominio de definición?
#        NO, puede que si tiene pocos pasos puede que justo no encuentre los ceros.
# =============================================================================

def temp(T):
    return -np.power(T, 4) + 10*np.power(T,3) - 32 * np.power(T,2) + 38 * T + 54
P5 = np.array([-1, 10, -32, 38, 54]).astype("float64")




def ejFinal(P):
    der = np.polyder(P)
    candidatos = sacaRaices(der, 0.001, [-10,50], 2000)
    if(np.max(np.polyval(P,candidatos)) > 0):
        return candidatos[np.argmax(np.polyval(P,candidatos))]
    print("La funcion nunca es calidad mayor a 0")
    return 0

def df6(x):
    return np.sin(x) - 1/5

def ejFinal2(f, der):
    candidatos = sacaRaices2(der, 0.001, [-10,50], 2000)
    candidato_ganador = candidatos[0]
    for candidato in candidatos:
        if(f(candidato_ganador) < f(candidato)):
            candidato_ganador = candidato
    if(f(candidato_ganador) > 0):
        return candidato_ganador
    print("La funcion nunca es calidad mayor a 0")
    return 0


# =============================================================================
# optima = ejFinal(P5)
# print(f"la temperatura optima es {optima}")
# 
# optima = ejFinal2(f6, df6)
# print(f"la temperatura optima de la no polinomica es {optima}")
# =============================================================================


def Form(x):
    return x**4 -10*x**3 - 20*x**2 + 360*x - 576


def Form2(x):
    return x**6 - 34 * x**5 + 471 * x**4 - 3388 * x**3 + 13279 * x**2 -26754*x + 21609
print(ejercicio2(Form2))