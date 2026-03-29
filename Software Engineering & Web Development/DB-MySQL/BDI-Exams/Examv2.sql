--1
/*Se desea obtener un listado de pueblos que incluya los pueblos donde viven los jefes de vendedores
que aplican comisiones superiores al 10%,
pero deben 
excluirse 
aquellos pueblos en los que vivan clientes 
que hayan realizado compras con descuento del 4% o inferior en las facturas 
y añadirse 
aquellos pueblos en los que vivan clientes los cuales en las facturas de hace 3 años (2020) se les aplicó un IVA del 16%.
Mostrar el nombre de la provincia y su población entre paréntesis, 
ejemplo: NAVARRA (PAMPLONA) dando un nombre a la columna resultante.
Ordenar el resultado descendentemente.
Nota: la resolución de esta consulta debe incluir el uso de al menos dos operadores conjuntistas. 
No debéis tener en cuenta descuentos o comisiones si estos no tienen ningún valor. (Número máximo de caracteres: 32000)*/ 

SELECT (P.NOMBRE || '(' || PR.NOMBRE || ')') AS PUEBLO_PROVINCIA
FROM PUEBLOS P 
JOIN PROVINCIAS PR ON PR.CODPRO = P.CODPRO
JOIN VENDEDORES V ON P.CODPUE = V.CODPUE 
WHERE CODVEN IN
    ( SELECT V.JEFE 
    FROM PUEBLOS P 
    JOIN VENDEDORES V ON V.CODPUE = P.CODPUE
    WHERE V.JEFE IS NOT NULL AND COMISION >10)
    
MINUS

SELECT (P.NOMBRE || '(' || PR.NOMBRE || ')')
FROM PUEBLOS P 
JOIN PROVINCIAS PR ON PR.CODPRO = P.CODPRO
JOIN CLIENTES C ON C.CODPUE = P.CODPUE 
WHERE C.CODCLI IN 
    ( SELECT F.CODCLI 
    FROM CLIENTES 
    JOIN FACTURAS F ON C.CODCLI = F.CODCLI 
    WHERE F.DTO <= 4 OR F.DTO IS NULL) 
    
UNION

SELECT (P.NOMBRE || '(' || PR.NOMBRE || ')')
FROM PUEBLOS P 
JOIN PROVINCIAS PR ON PR.CODPRO = P.CODPRO
JOIN CLIENTES C ON C.CODPUE = P.CODPUE
JOIN FACTURAS F ON C.CODCLI = F.CODCLI
WHERE IVA = 16 AND EXTRACT(YEAR FROM FECHA) = '2020';

--2


/*Obtener un listado de todos los artículos de la base de datos,
mostrando para cada uno de ellos el 
código del artículo, su descripción, 
el número de unidades que se hayan vendido (total_unidades_vendidas)
y el número de clientes que los hayan comprado (total_clientes) 
contabilizando sólo las ventas de las facturas con descuento mayor que 0.
Ordenar por la descripción del artículo ascendentemente.
CODIGO     ARTICULO       TOTAL_UNIDADES_VENDIDAS     TOTAL_CLIENTES
------     --------       -----------------------     -------------- 
Nota: En el caso de que no tengan unidades vendidas se deberá evitar mostrar NULL y mostrar 0,
usando por ejemplo la función COALESCE(argumento que puede ser NULL,0) 
y No debéis tener en cuenta descuentos si estos no tienen ningún valor.*/ 


SELECT T1.CODART, T1.DESCRIP, T1.TOTAL_UNIDADES_VENDIDAS, NVL(T2.NUMCLIENTES,0) AS NUM_CLIENTES 
FROM 
    (SELECT A.CODART AS CODART, A.DESCRIP AS DESCRIP, NVL(SUM(L.CANT),0) AS TOTAL_UNIDADES_VENDIDAS
    FROM ARTICULOS A 
    LEFT JOIN LINEAS_FAC L ON A.CODART=L.CODART GROUP BY A.CODART, A.DESCRIP) T1 
LEFT JOIN 
    (SELECT LA.CODART AS CODART, COUNT(F.CODCLI) AS NUMCLIENTES FROM lineas_fac LA 
    JOIN facturas F ON LA.CODFAC=F.CODFAC 
    WHERE NVL(F.DTO,0)>0 
    GROUP BY LA.CODART) T2 
ON T1.CODART=T2.CODART ORDER BY 2 ASC;

--3

/*La dirección de la empresa quiere hacer una provisión de artículos, para ello:
a. Crear la tabla 'articulos_provisiones' como resultado de una consulta que devuelva el código, 
la descripción y el valor 0 como el atributo provision,
de los diferentes artículos cuya diferencia entre el stock actual y el stock mínimo sea cero o menor
y tenga alguna venta con cantidad de cero o más unidades. 

b. Actualizar la provisión 
de cada artículo de la tabla 'articulos_provisiones' recién creada, con la suma de las unidades vendidas de cada correspondiente 
artículo durante estos cinco años de facturación divido entre el factor 4.1, redondeando hacia arriba usando la funcion CEIL(expresión) 
Nota: Algún artículo podría tener una provisión negativa (por alguna devolución).*/

create table articulos_provisiones as(
select a.codart, a.descrip,0 as provision 
from articulos a 
join lineas_fac li on a.codart = li.codart
where a.stock-a.stock_min <= 0 and li.cant >= 0);

UPDATE articulos_provisiones SET PROVISION = ( 
    SELECT CANT FROM(
        SELECT CEIL(SUM(LI.CANT)/4.1) AS CANT, A.CODART AS CODART FROM LINEAS_FAC LI
        JOIN ARTICULOS_PROVISIONES A ON (A.CODART = LI.CODART)
        GROUP BY A.CODART) T
    WHERE T.CODART = ARTICULOS_PROVISIONES.CODART);
    
SELECT * FROM ARTICULOS_PROVISIONES;

--4

/*Obtener un listado de pueblos cuya media de IVAs de compras sea superior al de la media de IVAs de entre todas las facturas
(cada factura de un cliente se considera una compra). 
Mostrar el nombre del pueblo y la media de IVAs de compras 

ordenado por nombre del pueblo ascendentemente y por media de IVAs de compras descendentemente.
PUEBLO      IVA_MEDIO_COMPRAS
------      ------------------
Nota: Contabiliza como 0 los IVAs nulos con la funcion NVL: NVL(columna,0)*/ 


SELECT ROUND(AVG(IVA),2) FROM FACTURAS;

SELECT P.NOMBRE AS PUEBLO , ROUND(NVL(AVG(F.IVA), 0),2) AS IVA_MEDIO_COMPRAS 
FROM PUEBLOS P 
JOIN CLIENTES C ON P.CODPUE = C.CODPUE 
JOIN FACTURAS F ON C.CODCLI = F.CODCLI
GROUP BY P.NOMBRE
HAVING ROUND(NVL(AVG(F.IVA), 0),2) > ( SELECT ROUND(AVG(IVA),2) FROM FACTURAS)
ORDER BY P.NOMBRE ASC, IVA_MEDIO_COMPRAS DESC;


