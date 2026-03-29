--EJERCICIO 1
/*Muestra el código de la comunidad y el nombre en euskera de las comunidades que tengan
algún biker nacido despúes del 02/03/82, añadiendo a este primer conjunto las comunidades
resultantes de quitar las que tengan algún equipo dentro de las categorías ('ELITE','F-M30','F-ELI'),
a las que tengan alguna sede con longitud menor a 7100 metros.
Ordena el resultado por el código de la comunidad ascendentemente y por el nombre en euskera descendentemente*/

SELECT COMUNIDADES.COD_COMU, NOMBRE_EUS
FROM COMUNIDADES 
INNER JOIN BIKERS ON (COMUNIDADES.COD_COMU=BIKERS.COD_COMU)
WHERE BIKERS.FECHA_NACIMIENTO > '02/03/82'
UNION
(SELECT COMUNIDADES.COD_COMU, NOMBRE_EUS
FROM COMUNIDADES 
INNER JOIN SEDES ON (SEDES.COD_COMU=COMUNIDADES.COD_COMU)
WHERE SEDES.LONGITUD < 7100
MINUS
SELECT COMUNIDADES.COD_COMU, NOMBRE_EUS
FROM COMUNIDADES 
INNER JOIN EQUIPOS ON (EQUIPOS.COD_COMU=COMUNIDADES.COD_COMU)
WHERE EQUIPOS.CATEGORIA IN ('ELITE','F-M30','F-ELI'));

--EJERCICIO 2
/*Obtén un listado en el que aparezcan todas las comunidades de la base de datos, mostrando para cada una de ellas
el código de comunidad, el nombre en euskera y el número de las carreras antes del 27/10/21
en sedes de cada comunidad como CARRERAS_SEDES.
Ordenado por CARRERAS_SEDES descendentemente.
Nota: Si alguna de las comunidades no tuviera carreras que cumplan esos criterios debe aparecer en el listado con 0.*/

SELECT COMUNIDADES.COD_COMU, COMUNIDADES.NOMBRE_EUS, COUNT(COD_CARRERA) "CARRERAS_SEDES"
FROM COMUNIDADES
LEFT JOIN SEDES ON (COMUNIDADES.COD_COMU=SEDES.COD_COMU)
JOIN CARRERAS ON (SEDES.COD_SEDE=CARRERAS.COD_SEDE)
WHERE CARRERAS.COD_CARRERA IN (
SELECT CARRERAS.COD_CARRERA
FROM CARRERAS
WHERE CARRERAS.FECHA_CARRERA < '27/10/21')
GROUP BY COMUNIDADES.COD_COMU, COMUNIDADES.NOMBRE_EUS;

--EJERCICIO 3
/*a) Primero crea una vista BIKERS_MAYOR_TIEMPO que para cada biker muestre su nombre y el mayor de los tiempos
de llegadas en una carrera de 5 vueltas como MAYOR_TIEMPO.*/
CREATE VIEW BIKERS_MAYOR_TIEMPO AS (
SELECT NOMBRE, MAX(TIEMPO_LLEGADA) as tiempo
FROM BIKERS 
INNER JOIN PARTICIPACIONES USING(COD_BIKER)
INNER JOIN CARRERAS C USING(COD_CARRERA)
WHERE COD_CARRERA IN(
    SELECT COD_CARRERA
    FROM CARRERAS 
    WHERE VUELTAS=5
)
GROUP BY NOMBRE);

SELECT * FROM BIKERS_MAYOR_TIEMPO;

/*b) a continuación utiliza la vista BIKERS_MAYOR_TIEMPO para mostrar los datos que nos devuelve la vista del
biker o bikers con el mayor MAYOR_TIEMPO.*/
SELECT *
FROM BIKERS_MAYOR_TIEMPO
WHERE TIEMPO IN (SELECT MAX(TIEMPO) FROM BIKERS_MAYOR_TIEMPO);

--EJERCICIO 4
/*Puebla las tablas con prefijo BTT_MTT_ que tenemos vacías en nuestra BBDD insertando en ellas los datos
que están disponibles en las tablas sin prefijo. Por ejemplo puebla BTT_MTT_BIKERS insertando los
datos de la tabla BIKERS y así con el resto. (Para evitar problemas accediendo a esquemas se incorporan
estas tablas vacías con prefijo BTT_MTT_ que simulan el esquema BTT_MTT.)

a) primero deberás proporcionar un alias más corto y manejable para las tablas que comienzan por BTT_MTT
creando sinónimos que incluyan el prefijo 'v', para utilizarlos para realizar las inserciones.
Por ejemplo, vBIKERS será el sinónimo de BTT_MTT_BIKERS. Crea sinónimos para todas y cada una de
las tablas que comienzan por BTT_MTT_.*/

CREATE SYNONYM vBIKERS FOR BTT_MTT_BIKERS;
CREATE SYNONYM vCARRERAS FOR BTT_MTT_CARRERAS;
CREATE SYNONYM vCOMUNIDADES FOR BTT_MTT_COMUNIDADES;
CREATE SYNONYM vEQUIPOS FOR BTT_MTT_EQUIPOS;
CREATE SYNONYM vPARTICIPACIONES FOR BTT_MTT_PARTICIPACIONES;
CREATE SYNONYM vPERTENENCIAS FOR BTT_MTT_PERTENENCIAS;
CREATE SYNONYM vSEDES FOR BTT_MTT_SEDES;
CREATE SYNONYM vTEMPORADAS FOR BTT_MTT_TEMPORADAS;

/*b) luego deberás crear varias secuencias que vamos a necesitar para poder insertar datos en las tablas vacías,
ya que hay 3 tablas de las vacías que cuentan con una clave sustituta o artifical que rellenaremos usando la
correspondiente secuencia:
- Crea una secuencia sin añadir cláusulas, con todos sus valores por defecto, para generar los COD_PERTENEN,
que usaremos al insertar las PERTENENCIAS.
- Crea otra secuencia que se inicie en -1 sea descendente y no tenga límite inferior para generar los COD_PARTICIPA,
que usaremos al insertar las PARTICIPACIONES.
- Y crea otra secuencia que comience en 300, se incremente de 40 en 40, con valor máximo 4300 y que
continue generando valores cuando alcance el máximo para generar los COD_TEMP, que usaremos al insertar
las TEMPORADAS.*/
CREATE SEQUENCE SEQ_PERTENENCIAS;

CREATE SEQUENCE SEQ_PARTICIPACIONES
START WITH -1
INCREMENT BY -1;

CREATE SEQUENCE SEQ_TEMPORADAS
START WITH 300
MAXVALUE 4300
INCREMENT BY 40
CYCLE;

/*c) finalmente puebla las tablas vacías BTT_MTT_ usando sus sinónimos, insertando los datos que tenemos en las
tablas sin prefijos. En los casos de las tablas que no tengas los correspondientes nuevos códigos a insertar
usa las secuencias creadas generando los códigos correspondientes.
Nota : Sigue el orden adecuado a la hora de rellenar las tablas para no violar las restricciones de
integridad referencial.*/
INSERT INTO vCOMUNIDADES
SELECT * 
FROM COMUNIDADES;

INSERT INTO vBIKERS
SELECT *
FROM BIKERS;

INSERT INTO vEQUIPOS
SELECT * 
FROM EQUIPOS;

INSERT INTO vSEDES
SELECT *
FROM SEDES;

INSERT INTO vTEMPORADAS
SELECT SEQ_TEMPORADAS.nextval, ANO, SISTEMA_PUNTOS
FROM TEMPORADAS;

INSERT INTO  vCARRERAS
SELECT *
FROM CARRERAS;

INSERT INTO vPARTICIPACIONES
SELECT SEQ_PARTICIPACIONES.nextval, COD_CARRERA, COD_BIKER, POSICION_LLEGADA, TIEMPO_LLEGADA
FROM PARTICIPACIONES;

INSERT INTO vPERTENENCIAS
SELECT SEQ_PERTENENCIAS.nextval, ANO, COD_BIKER, CODIGO_EQ, ROL
FROM PERTENENCIAS;

--EJERCICIO 5
/*Queremos almacenar el número de carreras de cada sede. Para ello, ejecuta la siguiente sentencia
ALTER TABLE SEDES ADD (num_carreras NUMBER DEFAULT 8 NOT NULL); para crear un campo num_carreras en la
tabla SEDES que sea obligatorio y con el valor 8 por defecto.
a) Actualiza con una sóla sentencia de actualización el número de carreras de cada sede con los datos que
hay en este momento en la base de datos.*/
ALTER TABLE SEDES ADD (num_carreras NUMBER DEFAULT 8 NOT NULL);

UPDATE SEDES
SET NUM_CARRERAS = (SELECT CUENTA FROM (SELECT SEDES.COD_SEDE, COUNT (CARRERAS.COD_CARRERA) CUENTA FROM SEDES
                    LEFT JOIN CARRERAS ON (CARRERAS.COD_SEDE = SEDES.COD_SEDE)
                    GROUP BY SEDES.COD_SEDE) AUX
                    WHERE AUX.COD_SEDE = SEDES.COD_SEDE);

/*b) Aplica una solución para que el número de carreras se actualice automáticamente para cualquier manipulación
de carreras (ya sea una inserción, una eliminación o una actualización).*/
CREATE OR REPLACE TRIGGER ACTUALIZA_SEDES
AFTER INSERT OR UPDATE OR DELETE ON CARRERAS
FOR EACH ROW
BEGIN
    CASE
        WHEN INSERTING THEN
            UPDATE SEDES
            SET NUM_CARRERAS = NUM_CARRERAS + 1
            WHERE COD_SEDE = :NEW.COD_SEDE;
        WHEN UPDATING THEN
            UPDATE SEDES
            SET NUM_CARRERAS = NUM_CARRERAS + 1
            WHERE COD_SEDE = :NEW.COD_SEDE;
            UPDATE SEDES 
            SET NUM_CARRERAS = NUM_CARRERAS - 1
            WHERE COD_SEDE = :OLD.COD_SEDE;
        WHEN DELETING THEN
            UPDATE SEDES
            SET NUM_CARRERAS = NUM_CARRERAS - 1
            WHERE COD_SEDE = :OLD.COD_SEDE;
    END CASE;
END;

/*c) Inserta una nueva carrera y comprueba que el número de carreras de sede se incrementa.
Cambia esa misma carrera de sede y comprueba cómo el número de carreras de cada respectiva sede se actualiza.
Elimina esa misma carrera a continuación y comprueba cómo el número de carreras de sede se reduce. */
INSERT INTO CARRERAS VALUES (7, 2022, '01/03/22', 'miCarrera', 3, 5);

UPDATE CARRERAS
SET CARRERAS.COD_SEDE = 4
WHERE CARRERAS.NOMBRE_CARRERA LIKE 'miCarrera';

DELETE FROM CARRERAS
WHERE CARRERAS.NOMBRE_CARRERA LIKE 'miCarrera';

--EJERCICIO 6
/*Para una integración entre dos aplicaciones se requiere cacheo, alta disponibilidad y externalización de la
lógica de negocio y se opta por compartir una tabla replicándola entre las bases de datos de forma síncrona.

A modo de entorno de pruebas prepararemos la replicación de una tabla en nuestra base de datos local, de
tal forma que cuando funcione se trasladará la solución para replicarla en la base de datos de la aplicación.

En concreto vamos a replicar la tabla COMUNIDADES, manteniendo sincronizada dicha réplica siguiendo estos pasos:

a) Crea la tabla de réplica COMUNIDADES_REPLICA a partir de la consulta de la tabla origen COMUNIDADES, añadiendo un
atributo FECHA_REPLICA usando la función SYSDATE y así comenzar con los datos inciales replicados, tal como
quede la tabla réplica (no es necesario añadir ninguna restricción de las que tiene la tabla origen).

En caso de no conseguir crea la réplica anterior del modo planteado, crea al memos la tabla
vacía ejecutando la siguiente sentencia, para poder crear el replicador:

CREATE TABLE COMUNIDADES_REPLICA (
COD_COMU CHAR(2),
NOMBRE_ESP VARCHAR2(100) NOT NULL,
NOMBRE_EUS VARCHAR2(100) NOT NULL,
NOMBRE_ENG VARCHAR2(100) NOT NULL,
FECHA_REPLICA DATE
);*/

CREATE TABLE REPLICA_COMUNIDADES (
COD_COMU CHAR(2),
NOMBRE_ESP VARCHAR2(100) NOT NULL,
NOMBRE_EUS VARCHAR2(100) NOT NULL,
NOMBRE_ENG VARCHAR2(100) NOT NULL,
REPLICA_FECHA DATE
);


INSERT INTO REPLICA_COMUNIDADES
SELECT COD_COMU, NOMBRE_ESP, NOMBRE_EUS, NOMBRE_ENG, SYSDATE
FROM COMUNIDADES;


/*b) Crea el replicador para que al manipular (insertar, actualizar o borrar) algún dato de la tabla origen
COMUNIDADES se produzca la misma manipulación en la tabla réplica COMUNIDADES_REPLICA, es decir:
En caso de inserción en la tabla origen COMUNIDADES: realizar la misma inserción incluyendo la fecha de la
réplica en la tabla réplica COMUNIDADES_REPLICA.
En caso de actualización en la tabla origen COMUNIDADES: realizar la misma actualización incluyendo la fecha de
la réplica en la tabla réplica COMUNIDADES_REPLICA.
En caso de eliminación en la tabla origen COMUNIDADES: realizar la misma eliminación en la tabla réplica COMUNIDADES_REPLICA.*/

CREATE OR REPLACE TRIGGER INSERTAR_REPLICA_COMUNIDADES 
AFTER INSERT ON COMUNIDADES 
    FOR EACH ROW
BEGIN
    INSERT INTO REPLICA_COMUNIDADES  VALUES(:new.COD_COMU, :new.NOMBRE_ESP, :new.NOMBRE_EUS, :new.NOMBRE_ENG, SYSDATE);
END;
/

CREATE OR REPLACE TRIGGER DELETEAR_REPLICA_COMUNIDADES 
BEFORE DELETE ON COMUNIDADES 
    FOR EACH ROW
BEGIN
    DELETE FROM REPLICA_COMUNIDADES  WHERE (COD_COMU = :old.COD_COMU);
END;
/

CREATE OR REPLACE TRIGGER ACTUALIZAR_REPLICA_COMUNIDADES 
BEFORE UPDATE ON COMUNIDADES
    FOR EACH ROW
BEGIN
    INSERT INTO REPLICA_COMUNIDADES  VALUES(:new.COD_COMU, :new.NOMBRE_ESP, :new.NOMBRE_EUS, :new.NOMBRE_ENG, SYSDATE);
    DELETE FROM REPLICA_COMUNIDADES  WHERE (COD_COMU = :old.COD_COMU);
END;

/*c) Comprueba que el replicador funciona correctamente con las 3 manipulaciones(insertando, actualizando y
eliminando) sobre la tabla origen COMUNIDADES. Y comprobando que se producen las mismas manipulaciones en la
tabla réplica COMUNIDADES_REPLICA.
Escribe el código que utilizas para realizar las manipulaciones y comprobaciones ya que también se evalua.*/
SELECT *
FROM COMUNIDADES;
SELECT *
FROM REPLICA_COMUNIDADES;
  
INSERT INTO COMUNIDADES VALUES('PI', 'PIPOLANDIA', 'PIPOAK','PIPOLAND');
SELECT *
FROM COMUNIDADES;
SELECT *
FROM REPLICA_COMUNIDADES;

UPDATE COMUNIDADES SET COD_COMU = 'PO'  WHERE COD_COMU = 'PI';
SELECT *
FROM COMUNIDADES;
SELECT *
FROM REPLICA_COMUNIDADES;

DELETE FROM COMUNIDADES  WHERE (COD_COMU ='PO');
SELECT *
FROM COMUNIDADES;
SELECT *
FROM REPLICA_COMUNIDADES;





