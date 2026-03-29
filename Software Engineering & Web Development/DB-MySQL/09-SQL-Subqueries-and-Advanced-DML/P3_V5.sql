--1
select round(avg(sum(li.precio * li.cant)), 4) as Importe
from lineas_fac li
group by li.codfac;

select round(avg(Suma),4) as Importe
from (
    select sum(li.precio * li.cant) as Suma
    from lineas_fac li
    group by li.codfac);
    
--2
select 
max(count(codpue)) as MAXIMO 
from clientes group by codpue;

select 
max(CUENTA) as MAXIMO
from (
    select count(codpue) as CUENTA
    from clientes
    group by codpue);
    
--3
select max(count(f.codcli)) as N?facturas
from facturas f
group by f.codcli;

select max(CUENTA_CLIENTES) as N?facturas
from (
    select count(f.codcli) as CUENTA_CLIENTES
    from facturas f 
    group by f.codcli
);

--4
select v.nombre, a.descrip, li.precio from articulos a 
join lineas_fac li on(li.codart = a.codart) 
join vendedores v on(v.codven = li.codven) 
where li.precio = (select min(li.precio) as Minimo from lineas_fac li);



--5
select count(distinct codcli) as Clientes_no_iva_16
from facturas 
where codcli not in (
                    select codcli 
                    from facturas
                    where iva = 16);

--6
select codfac from lineas_fac 
where precio = (
                select
                max(precio) 
                from lineas_fac 
                );
                
--7
select count(a.codart) articulos_no_comprados 
from articulos a 
where a.codart not in (
                        select codart
                        from lineas_fac);

--HACER ESTO SI
select (select count(a.codart) articulos_no_comprados 
from articulos a)          
-
(select count(distinct codart) articulos_no_comprados from lineas_fac f) as cuenta
from dual;

select count(*) as cuenta from(
select a.codart 
from articulos a          
minus
select f.codart
from lineas_fac f);

--8
select nombre
from clientes
where codcli
not in (
        select codcli
        from facturas);

--9
select count(codpue) as pueblos_sin_clientes
from pueblos
where codpue not in (
                    select codpue 
                    from clientes);
--10                    
select count(distinct codcli) as CLIENTES_TODAS_FAC_IVA_16
from(
select codcli
from facturas
where iva = 16
minus
select codcli
from facturas
where iva != 16 or iva is null);

--11
select descrip, count(descrip) 
from articulos A1 
where exists 
            (select descrip 
            from articulos A2 
            where a1.descrip = a2.descrip)
having count(descrip) > 1
group by a1.descrip; 


CREATE TABLE DUPLICADOS AS(
    select codart, descrip, precio from articulos a1
    where exists 
                (select a2.descrip, count(a2.descrip) 
                from articulos A2 
                where a1.descrip = a2.descrip
                having count(descrip) > 1
                group by a2.descrip)
    );
      


select codart, descrip, precio from articulos a1
    where exists 
                (select a2.descrip, count(a2.descrip) 
                from articulos A2 
                where a1.descrip = a2.descrip
                having count(descrip) > 1
                group by a2.descrip);
                
--12
--select *
delete 
from duplicados where codart in (
select codart from duplicados d1
    where not exists 
                (select * 
                from duplicados d2 
                where d1.descrip = d2.descrip and d1.precio > d2.precio));
                

select codart, descrip, precio from duplicados d1
    where not exists 
                (select * 
                from duplicados d2 
                where d1.descrip = d2.descrip and d1.precio > d2.precio);       
                
--13
insert into duplicados(codart, descrip, precio)(
select codart, descrip, precio
from articulos A 
where codart not in 
                (Select codart 
                from duplicados D 
                where A.codart = D.codart)
    and descrip in
                (Select descrip 
                from duplicados D 
                where A.descrip = D.descrip));
                
--14
select codart, descrip, stock 
from articulos a
where stock > 
            (Select max(cant)
            from lineas_fac li
            where li.codart = a.codart);
            
select codart, descrip, stock 
from articulos a 
join lineas_fac li using(codart) 
group by codart, descrip, stock  
having stock > max(cant);    

--15
ALTER TABLE facturas ADD total number(8,2);

update facturas f set total =
    (select sum(li.precio * li.cant) as SUMA 
    from lineas_fac li 
    where f.codfac = li.codfac 
    group by codfac);
                
select codfac, sum(precio * cant) as SUMA from lineas_fac group by codfac; 

update facturas f set total = 
    (select (sum(li.precio * li.cant * (1 + NVL(f.iva,0)/100) * (1 - NVL(f.dto,0)/100)) * (1 - NVL(f.dto,0)/100)) as SUMA 
    from lineas_fac li 
    where f.codfac = li.codfac
    group by li.codfac);

--16
select a.codart, a.descrip, avg(li.precio) as MEDIA_PRECIO 
from articulos a 
join lineas_fac li on(a.codart=li.codart)
having avg(li.precio) =   
                        (select max(avg(precio))
                        from lineas_fac
                        group by codart)
group by a.codart, a.descrip;
    
--17
select codfac, c.nombre from lineas_fac
join facturas using (codfac)
join clientes c using(codcli)
join articulos using(codart)
where articulos.precio in(select max(precio) as maximo from articulos);

--18
select codcli, meses
from 
    (select codcli, count(distinct extract (month from fecha)) as meses 
    from facturas
    group by codcli, extract(year from fecha))
where meses > 2;

select codcli, count(distinct extract (month from fecha)) as meses 
from facturas
group by codcli, extract(year from fecha) 
having count(distinct extract (month from fecha)) > 2;

--19
select a.codart, a.descrip from articulos a
minus
select a.codart, a.descrip from articulos a
join lineas_fac li on(li.codart = a.codart)
join facturas f on (f.codfac = li.codfac)
where f.fecha between '01/09/23' and '31/12/23';

--ESTO ESTA MAL PORQUE NO TIENE EN CUENTA LOS NO VENDIDOS
select a.codart, a.descrip from articulos a
left join lineas_fac li on(li.codart = a.codart)
left join facturas f on (f.codfac = li.codfac)
where f.fecha not between '01/09/23' and '31/12/23';

select cod, descrip from( 
select a.codart as cod, a.descrip as descrip, NVL(li.codart,0) from articulos a
join lineas_fac li on(li.codart = a.codart)
join facturas f on (f.codfac = li.codfac)
where f.fecha not between '01/09/23' and '31/12/23');

--20
select codart, descrip 
from 
    (select a.codart, a.descrip, count(v.codven) 
    from articulos a 
    join lineas_fac li on(li.codart = a.codart)
    join vendedores v on (li.codven = v.codven)
    where exists(
                select *
                from lineas_fac li1
                where li.codart = li1.codart
                and li.codven = li1.codven
                having count(*)>1)
    group by a.codart, a.descrip
    having count(v.codven)>1)
    order by descrip;

Select codart, descrip
from articulos
where codart in (select codart 
    from lineas_fac 
    group by codven,codart 
    having count(*)>1 )
order by descrip, codart;

Select DISTINCT articulos.codart,descrip
from articulos
join lineas_fac lf1 on (lf1.codart=articulos.codart)
join lineas_fac lf2 on (lf2.codart=lf1.codart AND lf1.codven=lf2.codven AND (lf1.codfac <> lf2.codfac OR lf1.linea<>lf2.linea));

--Txoco

select codart, descrip from(
Select count( codfac), codart, a.descrip, codven  from lineas_fac
join articulos a using(codart)
group by codven ,codart, a.descrip having count(codfac) >1 );

--21 MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM
select mes, factura
from 
    (select extract(month from fecha) as mes, count(codfac) as factura
    from facturas
    where extract(year from fecha) = 2023
    group by extract(month from fecha)
    having count(codfac)>1)
order by mes;

select extract(month from fecha) as mes, count(codfac) as facturas from facturas where extract(year from fecha) = '2023' and codcli in(
select codcli from facturas
where extract(year from fecha) = '2023'
group by codcli having count (codfac) > 1)
group by extract(month from fecha)order by extract(month from fecha);

--22
select extract(month from fecha) as mes, codcli, count(codfac) as facturas from facturas where extract(year from fecha) = '2023' and codcli in(
select codcli from facturas
where extract(year from fecha) = '2023'
group by codcli having count (codfac) > 1)
group by extract(month from fecha), codcli order by extract(month from fecha);

--23
select count(codart) from articulos
where codart in (
                select a.codart from articulos a 
                where a.stock > 5 and a.precio > 3
                minus
                select a.codart from articulos a 
                join lineas_fac l on (l.codart = a.codart)
                join facturas f on (f.codfac = l.codfac)
                where fecha between '01/10/22' and '31/12/22'
                );
          
--24
select codcli, nombre , direccion from clientes join facturas using(codcli)
minus
select codcli, nombre , direccion from clientes join facturas using(codcli) 
where extract(month from fecha) between 4 and 12;

--25
SELECT NOMBRE, NVL(CLIENTES,0) AS CLIEN
FROM provincias LEFT JOIN 
    (SELECT TABLA.PROVINCIA, COUNT(*) AS CLIENTES FROM
        (SELECT PR.NOMBRE AS PROVINCIA,PU.NOMBRE AS PUEBLO, CL.CODCLI, fa.codfac, FA.IVA, FA.FECHA
        FROM PROVINCIAS PR LEFT JOIN PUEBLOS PU USING(CODPRO)
        LEFT JOIN clientes CL USING (CODPUE)
        LEFT JOIN facturas FA ON CL.CODCLI=FA.CODCLI
        WHERE EXTRACT(YEAR FROM FA.FECHA)='2023'
        AND CL.CODCLI IN 
                        (SELECT CODCLI FROM FACTURAS
                        WHERE EXTRACT(YEAR FROM FECHA)='2023')
        AND CL.CODCLI NOT IN 
                            (SELECT CODCLI FROM FACTURAS
                            WHERE ((IVA IS NULL OR IVA=0) AND EXTRACT(YEAR FROM FECHA)='2023'))
        ) TABLA
    GROUP BY TABLA.PROVINCIA) T2
ON NOMBRE=T2.PROVINCIA order by NOMBRE;

select provincia, fecha, iva, codcli, codfac from provincias

--26
SELECT * FROM ARTICULOS WHERE CODART IN(
SELECT CODART
FROM (
select codart, sum(cant) as suma from lineas_fac
group by codart)
WHERE SUMA IN
(SELECT MAX(SUMA) FROM (
select codart, sum(cant) as suma from lineas_fac
group by codart)));

--27
CONTESTA

--28
select abs(y-x) 
from 
    (select avg(medias)as x 
    from( 
        select codfac, avg(descuentos) as medias 
        from( 
            select l.codfac, NVL(l.dto, 0) as descuentos 
            from lineas_fac l
            join facturas fa on fa.codfac = l.codfac 
            where extract(year from fa.fecha) <= '2021') 
            group by codfac)
            ), 
    (select avg(medias)as y 
    from( 
        select codfac, avg(descuentos) as medias 
        from( 
            select l.codfac, NVL(l.dto, 0) as descuentos 
            from lineas_fac l 
            join facturas fa on fa.codfac = l.codfac 
            where extract(year from fa.fecha) > '2021') 
            group by codfac)
            );


