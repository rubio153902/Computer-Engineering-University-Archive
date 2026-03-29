# -*- coding: utf-8 -*-
"""
Created on Mon Feb 17 08:54:24 2025

@author: Javi
"""
from sympy import *
import math
import numpy as np
import sympy as sp
# =============================================================================
# 1. ¿Qué ocurre si a o b son raíces?
#   Regula Falsi
#       Si uno de los extremos es raíz exacta, el método puede detenerse inmediatamente (converge en 1 iteración, ya que al evaluar f(a) o f(b), detecta f=0.
#   Secante
#       Si uno de los extremos es raíz, la siguiente iteración puede ser inestable, el método secante no siempre conserva un intervalo (no es garantista como bisección o Regula Falsi). Sin embargo, en general si un extremo es raíz, el método suele converger rápidamente.
# 
# 2. ¿Te ha fallado algún método en alguno de los ejemplos? ¿Qué puede pasar?
# Algunos casos típicos donde fallan:
#   Regula Falsi
# 
#       f3: Polinomios de grado alto con muchas inflexiones complican el ajuste de recta secante. El método avanza muy lentamente.
#       f6: Funciones trigonométricas en intervalos amplios pueden confundir el método al tener múltiples raíces. Si hay cambio de signo, pero la pendiente es muy pequeña, el método regula falsi puede volverse muy lento.
# 
#   Secante
#       El método secante puede fallar si f′ es muy pequeño, es decir, cuando la derivada es casi cero. En esos casos, el denominador en la fórmula de la secante es casi cero y genera saltos enormes.
#       En funciones con muchas oscilaciones (como f8​), puede confundirse entre raíces cercanas y oscilar entre puntos.
#  3. ¿Qué método necesita menos iteraciones? ¿Es siempre así?
# En general
#   La secante necesita menos iteraciones que regula falsi.
# Regula Falsi es más seguro (garantiza convergencia si hay cambio de signo).
# 4. Casos particulares: ¿f1 converge con Regula Falsi? ¿Algo raro?
# Converge.
# Se me hace raro que encuentra la raiz fuera del intervalo
# 
# 5. Casos particulares: ¿Por qué tarda tanto f3​ con Regula Falsi?
# En regula falsi, si el método cae en un intervalo donde hay una raíz de alta multiplicidad (derivada muy pequeña), la recta secante apunta casi horizontal y el avance es extremadamente lento.
#
# =============================================================================



def regula_falsi(f, a, b, tol, max_iter = 5000000):
    p = a - ((f(a)*(b-a))/(f(b)-f(a)))
    it = 0
    while (np.abs(f(p)) > tol and max_iter>it and f(a)*f(b)<0):
        if(f(a)*f(p) <= 0): #El cero está entre a y p
            b = p
        else: #El cero está entre c y b
            a = p
        p = a - ((f(a)*(b-a))/(f(b)-f(a)))
        it += 1
    if(it==0):
        print("No converge")
    elif(it==max_iter):        
        print(f"Se llego al maximo de iteraciones ({it}). P: {p}")
    else:
        print(f"Se realizan {it} iteraciones y p: {p}")
        print(a,b)
    return p

def secant(f, p_0, p_1, tol, max_iter = 10000):
    it = 0
    p = p_1 - (f(p_1)*(p_0-p_1))/(f(p_0)-f(p_1))
    while (np.abs(f(p)) > tol and max_iter>it):
        p_0 = p
        p = p_1 - ((f(p_1)*(p_0-p_1))/(f(p_0)-f(p_1)))
        it += 1
    print(f"Se realizan {it} iteraciones y p: {p}")
    return p



def f1(x):
    # f1(x) = x^3 - 97*x^2 + 640*x - 900
    return x**3 - 97*x**2 + 640*x - 900

def f2(x):
    # f2(x) = x^3 + 3.8*x^2 - 12.35*x + 5.1
    return x**3 + 3.8*x**2 - 12.35*x + 5.1

def f3(x):
    # f3(x) = 16*x^5 + 112*x^4 + 312*x^3 + 432*x^2 + 297*x + 81
    return 16*x**5 + 112*x**4 + 312*x**3 + 432*x**2 + 297*x + 81

def f4(x):
    # f4(x) = x^5 + 1791*x^4 - 50*x^3 - 89550*x^2 + 49*x + 87759
    return x**5 + 1791*x**4 - 50*x**3 - 89550*x**2 + 49*x + 87759

def f5(x):
    # f5(x) = exp(-x) - 1
    return math.exp(-x) - 1

def f6(x):
    # f6(x) = cos(x) - x^5
    return np.cos(x) - x**5

def f7(x):
    # f7(x) = exp(-x) - ln(x)  (definida para x > 0)
    return math.exp(-x) - math.log(x)

def f8(x):
    # f8(x) = 5*cos(2*x/(3*pi))
    return 5 * math.cos(2 * x / (3 * math.pi))

def Form(x):
    return x**4 -10*x**3 - 20*x**2 + 360*x - 576
def Form2(x):
    return x**6 - 34 * x**5 + 471 * x**4 - 3388 * x**3 + 13279 * x**2 -26754*x + 21609

regula_falsi(Form2,8,6, 0.001)

functions = [[f1, 10, 20], [f2, -100, 100], [f3, -1.3, 10], [f4, -10, 10], [f5, -2, 30], [f6, 0, 100] , [f7, 0.0001, 10000] ,[f8, -42, 4]]


i = 1
# =============================================================================
# for fs in functions:
#     f = fs[0]
#     a = fs[1]
#     b = fs[2]
#     print(f"regula_falsi f{i} , a:{a}, b:{b}")
#     i += 1
#     regula_falsi(f,a,b, 0.001)
#     print()
#     print()
# =============================================================================
    
# =============================================================================
#     
# for fs in functions:
#     f = fs[0]
#     a = fs[1]
#     b = fs[2]
#     print(f"secant f{i} , a:{a}, b:{b}")
#     i += 1
#     secant(f,a,b, 0.001)
#     print()
#     print()
# =============================================================================


# Definir la variable simbólica
x = sp.symbols('x')

# Definir las funciones simbólicas
f1_sym = x**3 - 97*x**2 + 640*x - 900
f2_sym = x**3 + 3.8*x**2 - 12.35*x + 5.1
f3_sym = 16*x**5 + 112*x**4 + 312*x**3 + 432*x**2 + 297*x + 81
f4_sym = x**5 + 1791*x**4 - 50*x**3 - 89550*x**2 + 49*x + 87759
f5_sym = sp.exp(-x) - 1
f6_sym = sp.cos(x) - x**5
f7_sym = sp.exp(-x) - sp.log(x)   # Definida para x > 0
f8_sym = 5 * sp.cos(2*x/(3*sp.pi))



# Calcular las derivadas simbólicas
f1_diff_sym = sp.diff(f1_sym, x)
f2_diff_sym = sp.diff(f2_sym, x)
f3_diff_sym = sp.diff(f3_sym, x)
f4_diff_sym = sp.diff(f4_sym, x)
f5_diff_sym = sp.diff(f5_sym, x)
f6_diff_sym = sp.diff(f6_sym, x)
f7_diff_sym = sp.diff(f7_sym, x)
f8_diff_sym = sp.diff(f8_sym, x)

# Convertir las expresiones simbólicas en funciones numéricas usando lambdify
f1 = sp.lambdify(x, f1_sym, 'math')
f2 = sp.lambdify(x, f2_sym, 'math')
f3 = sp.lambdify(x, f3_sym, 'math')
f4 = sp.lambdify(x, f4_sym, 'math')
f5 = sp.lambdify(x, f5_sym, 'math')
f6 = sp.lambdify(x, f6_sym, 'math')
f7 = sp.lambdify(x, f7_sym, 'math')
f8 = sp.lambdify(x, f8_sym, 'math')

f1_diff = sp.lambdify(x, f1_diff_sym, 'math')
f2_diff = sp.lambdify(x, f2_diff_sym, 'math')
f3_diff = sp.lambdify(x, f3_diff_sym, 'math')
f4_diff = sp.lambdify(x, f4_diff_sym, 'math')
f5_diff = sp.lambdify(x, f5_diff_sym, 'math')
f6_diff = sp.lambdify(x, f6_diff_sym, 'math')
f7_diff = sp.lambdify(x, f7_diff_sym, 'math')
f8_diff = sp.lambdify(x, f8_diff_sym, 'math')

# Definir el método de Newton-Raphson
def newton_raphson(f, df, p0, tol, max_iter=1000):
    p = p0
    for i in range(max_iter):
        fp = f(p)
        dfp = df(p)
        if abs(fp) < tol:
            print(f"Convergió en {i} iteraciones, p = {p}")
            return p
        # Evitar división por cero
        if dfp == 0:
            print("La derivada se hizo cero. El método falla.")
            return None
        p = p - fp/dfp
    print(f"Máximo de iteraciones alcanzado. p = {p}")
    return p

# Lista de funciones, sus derivadas, nombres y punto inicial (para f7 se usa 1)
funciones = [
    (f1, f1_diff, "f1", -10),
    (f2, f2_diff, "f2", -10),
    (f3, f3_diff, "f3", -10),
    (f4, f4_diff, "f4", -10),
    (f5, f5_diff, "f5", -10),
    (f6, f6_diff, "f6", -10),
    (f7, f7_diff, "f7",  1 ),   # f7 definida solo para x > 0
    (f8, f8_diff, "f8", -10)
]

tol = 0.001
# =============================================================================
# 
# for func, dfunc, nombre, p0 in funciones:
#     print(f"Aplicando Newton-Raphson para {nombre} con punto inicial p0 = {p0}")
#     newton_raphson(func, dfunc, p0, tol)
#     print()
# =============================================================================
form_sym = x**4 -10*x**3 - 20*x**2 + 360*x - 576
form_diff_sym = sp.diff(form_sym, x)
form = sp.lambdify(x, form_sym, 'math')
form_diff = sp.lambdify(x, form_diff_sym, 'math')

# =============================================================================
# (form, form_diff, "form", 30)
# print(f"Aplicando Newton-Raphson para form con punto inicial p0 = 30")
# newton_raphson(form, form_diff, 30, 0.0001)
# =============================================================================


form_sym = x**6 - 34 * x**5 + 471 * x**4 - 3388 * x**3 + 13279 * x**2 -26754*x + 21609
form_diff_sym = sp.diff(form_sym, x)
form = sp.lambdify(x, form_sym, 'math')
form_diff = sp.lambdify(x, form_diff_sym, 'math')
print(f"Aplicando Newton-Raphson para form con punto inicial p0 = 2")
newton_raphson(form, form_diff, 2, 0.001)
