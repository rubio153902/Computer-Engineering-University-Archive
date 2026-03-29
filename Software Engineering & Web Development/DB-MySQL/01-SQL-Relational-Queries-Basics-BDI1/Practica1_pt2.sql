--1
select * from areas order by codigo, nombre;

--2
select docencia.* from locales, docencia where docencia.curso = 1 and locales.capacidad>100 and docencia.local = locales.codigo;

--3
select distinct docencia.profesor,(apellido1 || ' ' || apellido2 || ',' || nombre_pila) as "NOMBRE_Y_APELLIDOS"  from docencia,profesores,asignaturas 
where profesores.codigo = docencia.profesor and docencia.siglas=asignaturas.siglas and asignaturas.nombre like 'Bases de Datos'
order by "NOMBRE_Y_APELLIDOS";

--4
select docencia.*, grupos.* from docencia, grupos, asignaturas
where asignaturas.nombre like 'Bases de Datos' 
and docencia.curso = grupos.curso and docencia.clase = grupos.clase and docencia.grupo = grupos.codigo and docencia.siglas = asignaturas.siglas;

--5
select distinct P.codigo, P.nombre_pila, A.nombre, A.alumnos 
from profesores P, docencia D, asignaturas A
where P.codigo = D.profesor and D.siglas = A.siglas 
order by A.alumnos desc, P.codigo;
--6
select distinct D.nombre || '(' || D.codigo || ')', G.nombre 
from departamentos D, areas A, profesores P, docencia O, grupos G
where D.codigo = A.departamento and A.codigo = P.area
and P.codigo = O.profesor and O.curso = G.curso and O.clase = G.clase and O.grupo = G.codigo;
--7
select distinct A.siglas, A.nombre, D.dia, D.hora, L.codigo, L.nombre 
from asignaturas A, docencia D, locales L
where A.siglas = D.siglas and D.local = L.codigo 
and(A.anualidad is null or A.siglas = 'ACo' or A.siglas = 'BDa' or A.siglas = 'DES' or A.siglas = 'Eco' or A.siglas = 'Fis-G')
order by A.siglas, D.dia, D.hora desc;
--8
select distinct A.nombre, G.nombre, (A.alumnos/A.grupos_practica) as AlumnosXGrupo
from asignaturas A, docencia D, grupos G
where A.siglas = D.siglas and D.curso = G.curso and D.clase = G.clase and D.grupo = G.codigo and D.clase = 'P' and D.hora not between 11.3 and 19.3
order by A.nombre, G.nombre;