--19
select max(alumnos) MAYOR_NUM_ALUMNOS, min(alumnos) MENOR_NUM_ALUMNOS, round(avg(alumnos),2) MEDIA_NUM_ALUMNOS from asignaturas, docencia
where asignaturas.siglas=docencia.siglas group by asignaturas.curso;

--20
select upper(nombre), edificio, max(curso) from locales,docencia where locales.codigo=docencia.local group by nombre,edificio order by nombre;

--21
select nombre NOMBRE,dia D, count(distinct profesor) as PROFESORES_NO_TIEMPO_COMPLETO
from docencia,profesores,asignaturas 
where asignaturas.siglas=docencia.siglas and docencia.profesor = profesores.codigo
and dedicacion != 'TC' 
group by nombre,dia having count(distinct profesor)>1;

--22
select nombre || '(' || rtrim(asignaturas.siglas) || ')' ASIGNATURA, round(alumnos/ count(*),2) ALUMNOS_POR_CLASE
from asignaturas, docencia 
where asignaturas.siglas=docencia.siglas 
group by asignaturas.siglas,nombre,alumnos;

--23
select nombre , count(distinct profesor) DISTINTOS_PROFESORES from docencia,grupos
where grupos.curso = docencia.curso and grupos.clase = docencia.clase and docencia.grupo = grupos.codigo
group by nombre;

--24
select nombre GRUPO from docencia,grupos 
where grupos.curso = docencia.curso and grupos.clase = docencia.clase and docencia.grupo = grupos.codigo
group by nombre having count(distinct profesor)=1;

--25
select (apellido1 || apellido2 || ',' || nombre_pila) NOMBRE_Y_APELLIDOS, count(distinct docencia.siglas) CUENTA_ASIGNATURAS from docencia,profesores
where docencia.profesor = profesores.codigo group by apellido1,apellido2,nombre_pila order by apellido1,apellido2,nombre_pila; 

--26
select apellido1 || '  ' || apellido2 || '  ' || nombre_pila NOMBRE_Y_APELLIDOS
from profesores,docencia where profesores.codigo=docencia.profesor
group by apellido1,apellido2,nombre_pila having count(DISTINCT siglas)>1 order by apellido1,apellido2,nombre_pila;

--27
select locales.nombre AULA, edificio EDIFICIO, round((convert(float,capacidad)-convert(float, alumnos)/count(*)),3) DIFERENCIS_ALUMNOS_X_CLASE, asignaturas.nombre ASIGNATURA, count(*) CLASES
from locales, asignaturas, docencia where locales.codigo=docencia.local AND docencia.siglas=asignaturas.siglas AND horas_practica!='0'
group by locales.nombre, edificio, capacidad, alumnos, asignaturas.nombre having (capacidad - alumnos/count(*))<=0 order by DIFERENCIS_ALUMNOS_X_CLASE;