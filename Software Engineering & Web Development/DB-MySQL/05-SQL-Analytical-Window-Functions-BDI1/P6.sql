--1
select idorden, fecha_orden, idcliente, idproducto, venta, max(venta) OVER(partition by idcliente) as MAX_VENTA from ordenes;

--2
select idorden, fecha_orden, idcliente, idproducto, venta, 
max(venta) OVER(partition by idcliente)  - min(venta) OVER(partition by idcliente)  as DIFF_VENTA 
from ordenes;

--3
select idorden, fecha_orden, idcliente, idproducto, venta, 
FIRST_VALUE(fecha_orden) OVER(partition by idcliente order by fecha_orden) as PRIMERA_ORDEN, 
fecha_orden - FIRST_VALUE(fecha_orden) OVER(partition by idcliente order by fecha_orden) as DIFF_DIAS_PRIMERA_ORDEN
from ordenes;

--4
select distinct segmento,
avg(beneficio) over(partition by segmento) as AVG_PROFIT_SEG,  
avg(beneficio) over() as AVG_PROFIT, 
avg(beneficio) over(partition by segmento) - avg(beneficio) over() as DIFF_PROFIT_SEG
from ordenes;

--5
select distinct d.estado, o.segmento, 
avg(beneficio) over(partition by segmento, estado) as AVG_PROFIT_SEG_STATE 
from destino d, ordenes o where d.CODIGOPOSTAL = o.codigopostal_destino;

--6
select distinct d.region, d.estado, sum(o.beneficio) over(partition by region, estado) as BENEFICIO_REGION, sum(avg(o.beneficio)) over(partition by region, estado) as BENEFICIO_MEDIA_REGION 
from destino d, ordenes o where d.CODIGOPOSTAL = o.codigopostal_destino
group by d.region, d.estado, o.beneficio
ORDER BY REGION ASC, ESTADO ASC;

--7
select distinct subcategoria, AVG_PROFIT_SUBCATEGORIA, RANKING from
(
select distinct p.subcategoria
, avg(o.beneficio) over(partition by p.subcategoria) as AVG_PROFIT_SUBCATEGORIA
, DENSE_RANK() over(partition by p.subcategoria order by avg(o.beneficio) desc) as RANKING
from producto p, ordenes o where P.IDPRODUCTO = O.IDPRODUCTO
group by p.subcategoria, o.beneficio
)
where RANKING<=5 order by RANKING asc;

--8
select D.CIUDAD, sum(O.BENEFICIO) AS Beneficio, NTILE(100) OVER (ORDER BY sum(O.BENEFICIO) DESC) AS Percentil_beneficio
from DESTINO D, ORDENES O
where O.CODIGOPOSTAL_DESTINO = D.CODIGOPOSTAL
group by D.CIUDAD
order by Percentil_beneficio;






