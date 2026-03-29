CREATE TABLE Tipo_Animal(
    Tipo_Animal VARCHAR(20),
    Lugar VARCHAR(20),
CONSTRAINT PK_Tipo_Animal PRIMARY KEY (Tipo_Animal)
);

CREATE TABLE Animal(
    CodAnimal VARCHAR(10),
    Tipo_Animal VARCHAR(20) NOT NULL,
    Produccion VARCHAR(6) NOT NULL,
    Peso NUMBER(4),
    Fecha_llegada DATE NOT NULL,
    Fecha_salida DATE,
CONSTRAINT PK_Animal PRIMARY KEY (CodAnimal),
CONSTRAINT CH_Produccion CHECK (PRODUCCION IN('CARNE', 'LACTEA', 'AMBAS')),
CONSTRAINT CH_Fecha CHECK (Fecha_llegada <= Fecha_salida OR Fecha_salida IS NULL),
CONSTRAINT FK_Tipo_Animal FOREIGN KEY (Tipo_Animal) REFERENCES Tipo_Animal (Tipo_Animal)
);
CREATE TABLE Trabajador(
	CodTrabajador VARCHAR(6),
	Nombre VARCHAR(20),
	Apellido1 VARCHAR(20),
	Apellido2 VARCHAR(20),
	Edad NUMBER(2),
	Sueldo NUMBER(5),
	Tipo_Contrato VARCHAR(1),
	Turno VARCHAR(10),
CONSTRAINT PK_Trabajador PRIMARY KEY(CodTrabajador),
CONSTRAINT CH_Edad CHECK (Edad >= 18),
CONSTRAINT CH_Contrato CHECK (Tipo_Contrato IN('F', 'T', 'I', 'V')),
CONSTRAINT CH_Turno CHECK (Turno IN ('M', 'T', 'N'))
);

CREATE TABLE GranjaEscuela(
	Fecha DATE,
	Colegio VARCHAR(20) NOT NULL,
	Cantidad NUMBER(3) NOT NULL,
CONSTRAINT PK_GranjaEscuela PRIMARY KEY(Fecha),
CONSTRAINT CH_Cantidad CHECK (Cantidad <= 150)
);


CREATE TABLE GranjaEscuela_Trabajador(
	CodTrabajador VARCHAR(6),
	Fecha DATE,
CONSTRAINT PK_GETrabajador PRIMARY KEY(CodTrabajador, Fecha),
CONSTRAINT FK_GET_CodTrabajador FOREIGN KEY (CodTrabajador) REFERENCES Trabajador (CodTrabajador),
CONSTRAINT FK_GET_Fecha FOREIGN KEY (Fecha) REFERENCES GranjaEscuela (Fecha)
);


CREATE TABLE M_ANIMAL (
	CodTrabajador VARCHAR(6),
	Labor VARCHAR(50),
	Tipo_Animal VARCHAR(20),
CONSTRAINT PK_MAnimal PRIMARY KEY (CodTrabajador, Labor),
CONSTRAINT FK_M_ATrabajador FOREIGN KEY (CodTrabajador) REFERENCES Trabajador (CodTrabajador),
CONSTRAINT FK_Animal FOREIGN KEY (Tipo_Animal) REFERENCES Tipo_Animal (Tipo_Animal)
);



CREATE TABLE M_Instalacion (
	CodTrabajador VARCHAR(6),
	Labor VARCHAR(50),
	Lugar VARCHAR(20),
CONSTRAINT PK_MInstalacion PRIMARY KEY (CodTrabajador, Labor),
CONSTRAINT FK_MTrabajador FOREIGN KEY (CodTrabajador) REFERENCES Trabajador (CodTrabajador)
);