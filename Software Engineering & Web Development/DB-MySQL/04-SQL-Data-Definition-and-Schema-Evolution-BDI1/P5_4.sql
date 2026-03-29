--1
alter table DEPENDIENTE add constraint CH_DEPENDIENTE check(parentesco in ('CONYUGE', 'DESCENDIENTE', 'ASCENDIENTE'));

--2
update empleado set cod_emp  = 0013 where nombre = 'PEDRO' and apellido = 'PEREZ';
/* No se puede cambiar porque es un campo que conecta con otras tablas y habria que cambiar los valores en todas estas.*/

--3
--primero insertamos a pedro perez de nuevo pero cambiendo el cod_emp utilizando una consulta--
--sabemos q su cod_emp es el 0001--
SELECT cod_emp
FROM empleado
WHERE nombre='PEDRO' AND apellido = 'PEREZ';

INSERT INTO empleado VALUES ('0013',
	
    (SELECT supervisor
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT nombre
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT apellido
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT fecha_ncto
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT genero --sexo estaba mal, corregido
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT salario
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'),
    
	(SELECT cod_dep
	FROM empleado
	WHERE nombre='PEDRO' AND apellido = 'PEREZ'));
	
UPDATE empleado SET supervisor = '0013'
WHERE supervisor = '0001';

UPDATE departamento SET jefe = '0013'
WHERE jefe = '0001';

UPDATE trabaja SET cod_emp = '0013'
WHERE cod_emp = '0001';

UPDATE dependiente SET cod_emp = '0013'
WHERE cod_emp = '0001';

DELETE empleado
WHERE nombre = 'PEDRO' AND apellido = 'PEREZ' AND cod_emp<>'0013';

--4
update empleado set supervisor = null where supervisor = '1001';
delete from empleado where cod_emp = '1001';

--5
alter table localizaciones rename to espacios;

--6
--desabilitamos la restriccion del departamento--
ALTER TABLE empleado MODIFY CONSTRAINT FK_emp_cod_dep DISABLE;
INSERT INTO EMPLEADO VALUES ('0013',NULL,'David','GUETTA','16/10/2004','V',10000,'013');
INSERT INTO DEPARTAMENTO VALUES ('013','FORMACION','0013');
--la activamos--
ALTER TABLE empleado MODIFY CONSTRAINT FK_emp_cod_dep ENABLE;

--7
update departamento set fecha_jefe = sysdate where fecha_jefe is null;
ALTER TABLE departamento add CONSTRAINT CH_fecha CHECK( fecha_jefe is not null);

--8
--Creo que antes la pk era nombre pero aqui ya tiene en cod_emp

--9
alter table departamento add AireAcondicionado varchar(20) NULL;
update departamento set AireAcondicionado = 'Activado' where cod_dep in 
(select e.cod_dep from empleado e, trabaja t where e.cod_emp = t.cod_emp group by e.cod_dep having sum(horas)>700 );

--10
update empleado set salario = 1.15 * salario where cod_emp in 
(select supervisor from empleado where supervisor is not null group by supervisor having count(*)>2);

--11
alter table proyecto add constraint FK_LOCALIZA FOREIGN KEY (cod_dep,localiza) REFERENCES espacios (cod_dep,localiza) ON DELETE CASCADE;

--12
ALTER TABLE TRABAJA ADD CONSTRAINT CH_NUMHORASMAX CHECK (HORAS<=180) NOVALIDATE;

--13

--14
CREATE TABLE SUPERVISORES(
	NSS VARCHAR2(15),
	NOMBRE VARCHAR2 (15),
	APELLIDO VARCHAR2(15),
	SALARIO NUMBER,
CONSTRAINT PK_SUPERVISORES PRIMARY KEY (NSS));

--15
alter table empleado add experiencia VARCHAR2(1);
ALTER TABLE EMPLEADO ADD CONSTRAINT CH_NIVELEMP_CODELIST CHECK (experiencia IN ('J','S','E'));

UPDATE EMPLEADO
SET experiencia =
CASE 
    WHEN (SYSDATE-FECHA_NCTO)/365.25 <= 30 THEN 'J' 
    WHEN (SYSDATE-FECHA_NCTO)/365.25 between 31 and 50 THEN 'S'
    ELSE 'E' 
END;

ALTER TABLE EMPLEADO MODIFY experiencia CHAR(1) NOT NULL;

select * from EMPLEADO order by FECHA_NCTO;


--16
DELETE empleado
WHERE nombre = 'SONIA' AND apellido = 'LOMA';

--17
update empleado set salario = 0.8* salario;
update empleado set salario = 10000 where salario > 10000;
alter table empleado add constraint ch_salario_max check(salario<=10000);

--18
alter table dependiente drop(genero) cascade constraints;
select * from user_constraints where table_name = 'DEPENDIENTE';

--19
alter table empleado add constraint CH_NOMBRE check(nombre is not null);
alter table empleado add constraint CH_APELLIDO check(apellido is not null);
alter table empleado add constraint CH_SALARIO check(salario is not null);

select nombre, apellido, salario from empleado order by salario desc;

--20
update empleado set salario = 0.85* salario where cod_emp = 0004;
alter table proyecto disable constraint FK_LOCALIZA;
update proyecto set cod_dep = 100 where cod_dep = 400;

alter table espacios disable constraint PK_LOCALIZACIONES;
update espacios set cod_dep = 100 where cod_dep = 400;

alter table espacios enable constraint PK_LOCALIZACIONES;
alter table proyecto enable constraint FK_LOCALIZA;

delete departamento where cod_dep = 400;
