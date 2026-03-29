--1
select nombre from vendedores
union
select nombre from clientes
order by nombre asc;

--2
select codpro, nombre from pueblos
union
select codpro, nombre from provincias
order by codpro asc;

--3
select nombre, direccion from vendedores
intersect
select nombre, direccion from clientes
order by nombre asc;

--4
select nombre, direccion from clientes
minus
select nombre, direccion from vendedores
order by nombre asc;

--5
select c.codcli, c.nombre, c.direccion, c.codpostal, pu.nombre, pr.nombre
from clientes c 
join facturas f on(c.codcli = f.codcli and f.codfac = 69)
join pueblos pu on (c.codpue = pu.codpue) 
join provincias pr on (pu.codpro = pr.codpro); 

--6
select c.codcli, c.nombre, c.direccion, (pu.nombre || '(' || pr.nombre || ')') as poblacion 
from clientes c
join pueblos pu on (c.codpue = pu.codpue) 
join provincias pr on (pu.codpro = pr.codpro and (pr.nombre = 'CASTELLON' or pr.nombre = 'ALICANTE' or pr.nombre = 'VALENCIA'));

--7
select art.descrip from articulos art
minus
select art.descrip from articulos art 
join lineas_fac li using(codart) 
join vendedores v on(v.codven = li.codven and v.nombre = 'MEDRANO FELIS, MIKEL');

--8
select c.codcli, c.nombre, f.codfac from clientes c left outer join facturas f on(c.codcli = f.codcli);

--9
select v.codven, v.nombre, f.codfac, f.fecha from vendedores v full outer join facturas f on (v.codven = f.codven)
minus
select v.codven, v.nombre, f.codfac, f.fecha from vendedores v join facturas f on (v.codven = f.codven);

--10
select c.codcli, c.nombre, f.codfac from clientes c left outer join facturas f on(c.codcli = f.codcli)
join pueblos pu on (c.codpue = pu.codpue) join provincias pr on (pu.codpro = pr.codpro)
where pr.nombre = 'CASTELLON';

--11
select c.codcli, c.nombre, f.codfac 
from clientes c 
join pueblos pu on (c.codpue = pu.codpue)
join provincias pr on (pu.codpro = pr.codpro ) 
left outer join facturas f on(c.codcli = f.codcli and pr.nombre = 'CASTELLON')
;

--12
select v.nombre, v.jefe from vendedores v
join pueblos pu on (v.codpue = pu.codpue) 
join provincias pr on (pu.codpro = pr.codpro)
where pr.nombre = 'CASTELLON';

--13
select c.codcli, c.nombre, c.codpostal, sum(li.precio * li.cant) as Importe
from clientes c join facturas f on (c.codcli = f.codcli)
join lineas_fac li on(f.codfac = li.codfac)
group by c.codcli, c.nombre, c.codpostal 
having sum(li.precio * li.cant) > 6000;

--14
-- Muestra el nombre y el codigo de cliente para los clientes de 'Valencia' que tengan mas de dos facturas
-- no se permiten lineas repetidas.

--15
select art.codart as Codigo, art.descrip, count(l.codart) as NUM_ClIENTES from articulos art 
left outer join lineas_fac l on (art.codart = l.codart)
group by art.codart, art.descrip order by count(l.codart) desc;

--16
select pu.nombre from pueblos pu 
join provincias p on (pu.codpro = p.codpro) where p.nombre = 'CASTELLON'
INTERSECT
select pu.nombre from pueblos pu 
join provincias p on (pu.codpro = p.codpro) where p.nombre <> 'CASTELLON';

--17
--HACERLO

--18
--count(f.codcli)
select c.codcli, c.nombre, count(distinct f.codfac) as FACTURAS, count(li.codfac) as LINEAS
from clientes c
left outer join facturas f on (c.codcli = f.codcli)
left outer join lineas_fac li on(f.codfac = li.codfac)
group by c.codcli, c.nombre 
order by FACTURAS Desc, LINEAS Desc;

--19
select a.codart, a.descrip, 
li1.precio as PRECIO_ANTERIOR, f1.fecha as fecha_anterior,
li2.precio as PRECIO_POSTERIOR, f2.fecha as fecha_posterior
from articulos a
join lineas_fac li1 on (a.codart = li1.codart)
join facturas f1 on (li1.codfac = f1.codfac)
join lineas_fac li2 on (a.codart = li2.codart)
join facturas f2 on (li2.codfac = f2.codfac)
where f1.fecha < f2.fecha and li2.precio > li1.precio * 1.1;


--20
select c.nombre from clientes c
join vendedores v on (c.codpue = v.codpue and c.nombre = v.nombre)
order by c.nombre;

--21
select a.codart, a.descrip
from articulos a 
where a.precio>90
minus
select a.codart, a.descrip 
from articulos a 
join lineas_fac li on (li.codart = a.codart) 
join facturas f on (f.codfac = li.codfac)
where extract(year from f.fecha) = 2023 and li.cant >= 10 ;

--asi no e
select a.codart, a.descrip 
from articulos a 
left outer join lineas_fac li on (li.codart = a.codart and li.cant >= 10) 
left outer join facturas f on (f.codfac = li.codfac and extract(year from f.fecha) = 2023)
where a.precio>90;


