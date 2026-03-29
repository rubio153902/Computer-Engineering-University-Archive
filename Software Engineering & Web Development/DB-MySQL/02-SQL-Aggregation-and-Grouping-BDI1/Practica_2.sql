--1
select count (*) NUMASIGNATURAS from asignaturas;


--2
select count (*) NUMANUALES from asignaturas where anualidad = 'A';

--3
select max(alumnos) MAXALUMNOS from asignaturas;

--4
select avg(alumnos) MEDALUMNOS from asignaturas;

--5
select sum(alumnos) SUMALUMNOS from asignaturas;

--6
select profesor PROFESOR, count (*) DOCENCIA from docencia group by profesor;

--7
select profesor PROFESOR, count (*) DOCENCIA from docencia group by profesor having count(*)>10;

--8
select sum(horas_teoria) TOTALHORASTEORIA, sum(horas_practica) TOTALHORASPRACTICA from asignaturas, docencia where asignaturas.siglas=docencia.siglas;

--9
select sum(horas_teoria) TOTALHORASTEORIA, sum(horas_practica) TOTALHORASPRACTICA from asignaturas,
docencia where 
asignaturas.siglas=docencia.siglas AND anualidad = 'A' AND profesor>30;

--10
select count(*) NUMASIG, avg(horas_practica) MHORASPRACTICAS
from asignaturas, 
docencia where asignaturas.siglas=docencia.siglas 
AND anualidad = 'A' AND profesor>30;

--11
select max(capacidad) MAXCAPACIDAD from locales;

--12
select max(capacidad) MAXCAPACIDAD from locales,docencia,asignaturas
where asignaturas.siglas=docencia.siglas AND locales.codigo=docencia.local AND horas_practica>0 ;

--13
select count (*) LOCALES1 from locales where situacion like 'Planta Primera%';

--14
select situacion SITUACION, count(*) LOCALES from locales group by situacion;

--15
select dia D, min(hora) PRIMERA_HORA, max(hora) ULTIMA_HORA from docencia group by dia order by dia; 

--16
select anualidad A,count (*) NUM_ASIGNATURAS, avg(creditos), min(alumnos) from asignaturas where anualidad != 'A'  or anualidad is null group by anualidad order by anualidad;

--17
select asignaturas.siglas SIGLAS, nombre NOMBRE 
from asignaturas,docencia where asignaturas.siglas=docencia.siglas 
group by asignaturas.siglas, nombre having count(*) between 10 and 20 order by nombre;

--18
select hora HORA, count(dia) NUM_DIAS 
from asignaturas, docencia
where asignaturas.siglas=docencia.siglas and nombre = 'Algebra'
group by hora having count(*) > 1 order by NUM_DIAS DESC, hora;