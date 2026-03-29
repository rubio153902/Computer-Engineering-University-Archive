--1
DESC DEPHOSPITAL;
DESC EMPLEADO;
DESC HOSPITAL;
DESC INGRESOS;
DESC PACIENTE;
DESC TRABAJA;

--2
SELECT * FROM DEPHOSPITAL;
SELECT * FROM  EMPLEADO;
SELECT * FROM  HOSPITAL;
SELECT * FROM  INGRESOS;
SELECT * FROM  PACIENTE;
SELECT * FROM  TRABAJA;

--3
select CODHOSP, NOMHOSP, numemp from hospital where ciudad = 'Pamplona';

--4
select count(*) TOTAL from hospital;

--5
select count(*) TOTAL from hospital where numemp>4;

--6
select * from empleado order by CUALIFICACION;

--7
select count(*) TOT_AUXILIARES from empleado where cualificacion = 'AUXILIAR';

--8
select count(*) TOT_AUX_DEP3 from empleado where cualificacion = 'AUXILIAR' and depar = 'D3';

--9
select nomhosp HOSPITAL, count(*) TOT_AUX_DEP3 from empleado,hospital,trabaja
where empleado.dni=trabaja.dni and trabaja.codhosp = hospital.codhosp and cualificacion = 'AUXILIAR' and depar = 'D3'
group by nomhosp;

--10
CREATE VIEW doctores_pediatria as 
SELECT DNI, NOMBRE, DEPAR from empleado 
where cualificacion = 'DOCTOR' and depar = 'D3';

--11
select empleado.dni, ap1, sueldo, codhosp
from empleado, trabaja where empleado.dni = trabaja.dni;

--12
select empleado.dni, ap1, sueldo, count(trabaja.codhosp)
from empleado, trabaja, hospital 
where empleado.dni = trabaja.dni and trabaja.codhosp = hospital.codhosp
group by empleado.dni, ap1, sueldo order by count(trabaja.codhosp) DESC;

--14
create view ingresos_pediatria as 
select dephospital.nomdept, count(fecha) as INGRESOS 
from ingresos, empleado, dephospital 
where ingresos.dni = empleado.dni 
and empleado.depar = dephospital.coddept
and fecha >= '01/01/2019' and dephospital.nomdept = 'PEDIATRIA' 
group by dephospital.nomdept;

--15
select ingresos.*,hospital.nomhosp, empleado.ap1 from ingresos, empleado, hospital, trabaja
where ingresos.dni = empleado.dni 
and empleado.dni = trabaja.dni 
and trabaja.codhosp = hospital.codhosp;

--16
select sum(numemp) TOTAL_EMPLEADOS from hospital;

--17
select codhosp, numemp from hospital;

--18
select max(sueldo) as MAXIMO, min(sueldo) as MINIMO, round(avg(sueldo),6) as MEDIA from empleado;

--19
select max(empleado.sueldo) as MAXIMO, min(empleado.sueldo) as MINIMO, avg(empleado.sueldo) as MEDIA
from empleado, ingresos, paciente
where empleado.dni = ingresos.dni
and ingresos.historial = paciente.historial
and paciente.nombre = 'García';

--20
select max(sueldo) as MAXIMO, min(sueldo) as MINIMO, avg(sueldo) as MEDIA
from empleado
where depar = 'D3';

--21
select depar, round(avg(sueldo),2) as MEDIA from empleado
group by depar order by depar;

--22
select depar, round(avg(sueldo),2) as MEDIA from empleado
group by depar having avg(sueldo)>400;

--23 
select cualificacion, sum(sueldo) from empleado
group by cualificacion order by sum(sueldo) DESC;

--24
select nomhosp, sum(numemp) from hospital group by nomhosp having sum(numemp)>0;

--25
select distinct dni from ingresos;

--26
select ingresos.historial, ingresos.fecha, hospital.codhosp, hospital.nomhosp, empleado.ap1, empleado.direccion, dephospital.nomdept 
from dephospital,empleado,hospital,ingresos,trabaja
where ingresos.dni = empleado.dni 
and empleado.dni = trabaja.dni 
and trabaja.codhosp = hospital.codhosp
and ingresos.codhosp = hospital.codhosp
and empleado.depar = dephospital.coddept;

--27
select ciudad, count(historial) from ingresos, hospital
where ingresos.codhosp = hospital.codhosp group by ciudad;

--28
select nomdept, count(historial) from ingresos, dephospital, empleado
where ingresos.dni = empleado.dni and empleado.depar = dephospital.coddept and ingresos.fecha> '31/12/18'
group by nomdept ;

--29
select ciudad, nomdept, count(historial) from ingresos, dephospital, empleado, hospital
where ingresos.dni = empleado.dni and empleado.depar = dephospital.coddept 
and ingresos.fecha> '31/12/18' and ingresos.codhosp = hospital.codhosp 
group by ciudad, nomdept ;

--30
create view pacientes_varios_ingresos as 
select paciente.nombre as NOMBRE, count(ingresos.historial) as VISITAS from ingresos, paciente
where ingresos.historial = paciente.historial group by paciente.nombre
having count(ingresos.historial)>2;

