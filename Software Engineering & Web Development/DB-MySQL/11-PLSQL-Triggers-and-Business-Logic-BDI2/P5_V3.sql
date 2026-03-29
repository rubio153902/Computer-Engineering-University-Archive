--2
CREATE TABLE ESTADISTICAS(
    nombre_tabla VARCHAR(30),
    nActualizaciones NUMBER DEFAULT 0,
    nBorrado NUMBER DEFAULT 0,
    nInserciones NUMBER DEFAULT 0,
    CONSTRAINT pk_estadisticas PRIMARY KEY (nombre_tabla)
);

INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('CICLISTA');
INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('EQUIPO');
INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('ETAPA');
INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('LLEVA');
INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('MAILLOT');
INSERT INTO ESTADISTICAS (nombre_tabla) VALUES('PUERTO');


CREATE OR REPLACE TRIGGER control_actualizaciones_ciclista
BEFORE INSERT OR UPDATE OR DELETE ON CICLISTA
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'CICLISTA';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'CICLISTA';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'CICLISTA';
  END CASE;
END;
/

CREATE OR REPLACE TRIGGER control_actualizaciones_EQUIPO
BEFORE INSERT OR UPDATE OR DELETE ON EQUIPO
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'EQUIPO';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'EQUIPO';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'EQUIPO';
  END CASE;
END;
/

CREATE OR REPLACE TRIGGER control_actualizaciones_ETAPA
BEFORE INSERT OR UPDATE OR DELETE ON ETAPA
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'ETAPA';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'ETAPA';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'ETAPA';
  END CASE;
END;
/

CREATE OR REPLACE TRIGGER control_actualizaciones_LLEVA
BEFORE INSERT OR UPDATE OR DELETE ON LLEVA
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'LLEVA';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'LLEVA';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'LLEVA';
  END CASE;
END;
/

CREATE OR REPLACE TRIGGER control_actualizaciones_MAILLOT
BEFORE INSERT OR UPDATE OR DELETE ON MAILLOT
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'MAILLOT';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'MAILLOT';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'MAILLOT';
  END CASE;
END;
/

CREATE OR REPLACE TRIGGER control_actualizaciones_PUERTO
BEFORE INSERT OR UPDATE OR DELETE ON PUERTO
BEGIN
  -- Flags are booleans and can be used in any branching construct.
  CASE
    WHEN INSERTING THEN
      UPDATE ESTADISTICAS set nInserciones = nInserciones + 1 where nombre_tabla = 'PUERTO';
    WHEN UPDATING THEN
      UPDATE ESTADISTICAS set nActualizaciones = nActualizaciones + 1 where nombre_tabla = 'PUERTO';
    WHEN DELETING THEN
      UPDATE ESTADISTICAS set nBorrado = nBorrado + 1 where nombre_tabla = 'PUERTO';
  END CASE;
END;
/

--3
CREATE SEQUENCE CODEQU_SEQ;


CREATE SEQUENCE CODCIC_SEQ
MAXVALUE 1000
START WITH 1000
INCREMENT BY -1;

CREATE SEQUENCE CODETA_SEQ
MAXVALUE 10000
START WITH 100
INCREMENT BY 10
CYCLE;


CREATE SEQUENCE CODPUE_SEQ
MAXVALUE 1200
MINVALUE 99
START WITH 100
INCREMENT BY 2
NOCYCLE;

CREATE SEQUENCE codeta_seq 
START WITH 310 
INCREMENT BY 10 
MAXVALUE 10000 CYCLE; 

CREATE SEQUENCE codpue_seq 
START WITH 15;

CREATE OR REPLACE TRIGGER alta_etapa
--BEFORE INSERT ON CINE --En este caso no da lo mismos BEFORE-AFTER, con BEFORE Error antes de las restricciones la FK de Sala no encuentra el cine
AFTER INSERT ON ETAPA 
FOR EACH ROW
BEGIN
	INSERT INTO PUERTO (codpue, nompuerto, numetapa) VALUES (CODPUE_SEQ.NEXTVAL, 'Puerto', :new.numetapa);
END;
/

INSERT INTO ETAPA (codeta, numetapa, kms, salida, llegada) VALUES (CODETA_SEQ.NEXTVAL, 100, 69, 'Pamplona', 'Javier');


--4
--a)
CREATE OR REPLACE TRIGGER once_integrantes_max
BEFORE INSERT ON ciclista
FOR EACH ROW
DECLARE
integrantes INTEGER;
BEGIN
    SELECT count(*) INTO integrantes
    FROM ciclista
    WHERE codequ = :new.codequ;
    IF integrantes >= 11 THEN
        raise_application_error (-20001,'el ciclista' || :new.nombre|| ' no puede formar
     parte del equipo con código ' || :new.codequ || ', pues ya cuenta con el número máximo de ciclistas
        (11) ');
    END IF;
END;
/
INSERT INTO CICLISTA VALUES(200, 'Javier', 20, codcic_seq.nextval,3);

--b)
CREATE OR REPLACE TRIGGER once_integrantes_max
AFTER INSERT OR UPDATE ON ciclista
DECLARE
integrantes INTEGER;
BEGIN
    SELECT max(count(*)) INTO integrantes
    FROM ciclista
    group by codequ;
    IF integrantes > 11 THEN
        raise_application_error (-20001,'alcanzado máximo numero de corredores, ningún equipo puede tener
más de 11 corredores');
    END IF;
END;
/

--5

CREATE TABLE HISTORICOS(
    codcic NUMBER,
    dorsal NUMBER,
    nombre VARCHAR2(30),
    codequ NUMBER,
    fecha_baja DATE
);

CREATE OR REPLACE TRIGGER BAJA_CICLISTA
BEFORE 
DELETE ON CICLISTA
FOR EACH ROW
BEGIN
    INSERT INTO HISTORICOS VALUES(:OLD.codcic, :OLD.dorsal, :OLD.nombre, :OLD.codequ, sysdate);
END;
/

--6
DELETE FROM CICLISTA WHERE EDAD >= 36;

--7
CREATE OR REPLACE TRIGGER ON_UPDATE_DORSAL_CASCADE
BEFORE UPDATE OF dorsal ON ciclista 
FOR EACH ROW
BEGIN
	UPDATE etapa SET dorsal = :new.dorsal 
	WHERE dorsal = :old.dorsal;
    
    UPDATE puerto SET dorsal = :new.dorsal 
	WHERE dorsal = :old.dorsal;
    
    UPDATE lleva SET dorsal = :new.dorsal 
	WHERE dorsal = :old.dorsal;
END;
/
DROP TRIGGER MAX_11_CICLISTAS;
UPDATE ciclista set dorsal = dorsal + 100
where codequ = (select codequ from equipo where nomequipo = 'Banesto');

--8

INSERT INTO EQUIPO (CODEQU, NOMEQUIPO) VALUES (CODEQU_SEQ.NEXTVAL, 'SIN EQUIPO');


CREATE OR REPLACE TRIGGER BAJA_EQUIPO
BEFORE DELETE ON EQUIPO
FOR EACH ROW 
BEGIN
    
    UPDATE CICLISTA SET CODEQU = 41
    WHERE CODEQU = :OLD.CODEQU;
END;
/

ALTER TABLE CICLISTA
DROP CONSTRAINT FK_cicl_equipo;

ALTER TABLE CICLISTA
ADD CONSTRAINT FK_cicl_equipo FOREIGN KEY (codequ) REFERENCES equipo;

DELETE FROM EQUIPO WHERE NOMEQUIPO = 'ONCE';


--9
CREATE OR REPLACE TRIGGER NI_BORRAR_NI_UPDATE_SIN_EQUIPO
BEFORE DELETE OR UPDATE ON EQUIPO
FOR EACH ROW 
BEGIN
    IF :OLD.CODEQU = 41 THEN
        raise_application_error (-20002,'el equipo "SIN EQUIPO" no se puede borrar ni cambiar su código');
    END IF;
END;
/

DELETE FROM EQUIPO WHERE nomequipo = 'SIN EQUIPO';

UPDATE EQUIPO SET codequ = 26 WHERE nomequipo = 'SIN EQUIPO';


--10

CREATE OR REPLACE TRIGGER MOVER_NUEVO_EQUIPO
AFTER INSERT ON EQUIPO
FOR EACH ROW 
BEGIN
    UPDATE CICLISTA SET CODEQU = :NEW.CODEQU WHERE CODEQU = 41;
END;
/

INSERT INTO EQUIPO VALUES (CODEQU_SEQ.NEXTVAL,  'Liberty Seguros', 'Manuel Saiz');

--11

DELETE FROM EQUIPO WHERE NOMEQUIPO = 'Banesto';

INSERT INTO EQUIPO VALUES (CODEQU_SEQ.NEXTVAL,  'Movistar', 'Miguel Echevarria');

