--1
select * from departamentos;

--2
select * from areas;

--3
select * from locales where capacidad>30;

--4
select * from locales where capacidad>30 and edificio = 'EGB';

--5
select * from docencia order by profesor, siglas;

--6
select id,profesor,siglas,periodicidad from docencia;

--7
select * from asignaturas where horas_practica>0 and horas_teoria>0;

--8
select * from asignaturas where horas_practica>0 or horas_teoria>0;

--9
select * from asignaturas where (horas_practica>0 or horas_teoria>0) and alumnos>30;

--10
select distinct grupo from docencia;

--11
select * from locales where edificio like 'e%'; 

--12
select * from locales where capacidad between 30 and 80;

--13
select * from locales where situacion not like 'Planta Primera';

--14
select siglas,nombre,creditos,curso,anualidad,clase,horas_teoria,horas_practica,(horas_practica*1.1)
as previsión_profesorado ,grupos_teoria,grupos_practica,alumnos 
from asignaturas where horas_practica>0;

--15
select ('El área de código ' || codigo || ' pertenece al departamento ' || departamento) as codigo_y_departamento from areas;

--16
select distinct (codigo || '-' || apellido1 || ' ' || apellido2 || ',' || nombre_pila) as profesores_docencia  from profesores where activo=1;