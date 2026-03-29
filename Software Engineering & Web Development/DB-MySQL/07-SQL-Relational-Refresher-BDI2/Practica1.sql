--3
INSERT INTO Proveedores (codigpro, cifpro, nombrpro, direcpro, cpostpro, localpro, telefpro, faxpro, procepro) VALUES 
('P005', 'A12345678', 'Gomez Sanz,Antonio', 'Mayor,18', '26070', 'Logroño', '(34) 942 202 022', '(34) 941 123 123', 'UE');

--4
UPDATE Proveedores set emailpro = 'mailto:gil@cancan.es' where nombrpro = 'Gil Perez, Jon';

--5
delete Proveedores where localpro = 'Logroño';

--6
select * from Articulos;

--7
select nombrpro, telefpro from Proveedores;

--8
select * from Articulos where preunart > 180 and stockart <= 100;

--9
select * from Articulos where preunart between 180 and 300;

--10
select * from Proveedores where localpro in ('Pamplona', 'Donosti', 'Barcelona');

--11
select codigpro, cifpro, nombrpro, direcpro, cpostpro, localpro from Proveedores where nombrpro >= 'A' and nombrpro < 'H';


--12
select codigpro, cifpro, nombrpro, direcpro, cpostpro, localpro from Proveedores where emailpro is NULL;

--13
select distinct pr.codigpro, pr.nombrpro, pr.direcpro, pr.localpro from Proveedores pr join pedidos pe on (pr.codigpro = pe.codigpro)
where pe.fechaped between '20/1/2022' and '15/9/2022';

--14
select art.codigart, art.descrart from articulos art, pedidos pe, lineas li where 
li.numped = pe.numped and li.codigart = art.codigart and pe.fechaped between '15/5/2022' and '30/5/2022';


--15
select distinct l1.numped, l1.numlin, l1.codigart from Lineas l1, Lineas L2 where
l1.numped = L2.numped and l1.codigart = L2.codigart and l1.numlin != L2.numlin;

--16
select
case
when preunart>200 then preunart
else 10 end as mi_precio
from articulos;

--17
select pr.codigpro, pr.nombrpro from Proveedores pr join pedidos pe on (pr.codigpro = pe.codigpro)
where pr.localpro = 'Donosti' and pe.fechaped between '24/09/2022' and '21/11/2022';

--18
select count(codigart) as cantidad, max(preunart) as max, min(preunart) as min, avg(preunart) as avg, sum(preunart*stockart) as valoracion from articulos;

--19
select numped, fechaped, extract(day from fechaped), extract(month from fechaped), extract(year from fechaped), to_char(fechaped, 'day') from pedidos;

--20
select l.numped, sum(l.preunlin * l.unilin * (1-desculin/100)) as importe 
from pedidos pe join lineas l on (l.numped = pe.numped ) group by l.numped;





