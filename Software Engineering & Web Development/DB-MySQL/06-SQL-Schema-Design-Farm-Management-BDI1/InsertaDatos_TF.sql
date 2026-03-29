
--Insert TABLA TIPO_ANIMAL
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('VACA','Ganaderia sur');
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('GALLINA','Corral sur');
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('CERDO','Corral oeste');
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('OVEJA','Corral este');
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('CABRA','Corral norte');
    INSERT INTO Tipo_Animal (Tipo_Animal, Lugar) VALUES ('CABALLO','Establo');

--Insert TABLA ANIMAL


    -- Inserts para Vaca
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('V-001','VACA','AMBAS',500,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('V-002','VACA','CARNE',520,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('V-003','VACA','LACTEA',510,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('V-004','VACA','AMBAS',490,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('V-005','VACA','LACTEA',480,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('V-006','VACA','CARNE',500,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('V-007','VACA','AMBAS',510,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('V-008','VACA','LACTEA',480,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('V-009','VACA','CARNE',520,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('V-010','VACA','AMBAS',500,'05/01/2021','10/06/2029');
    
    -- Inserts para Cerdo
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CER-001','CERDO','AMBAS',480,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CER-002','CERDO','CARNE',500,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CER-003','CERDO','LACTEA',490,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CER-004','CERDO','AMBAS',510,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CER-005','CERDO','LACTEA',480,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CER-006','CERDO','CARNE',520,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CER-007','CERDO','AMBAS',510,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CER-008','CERDO','LACTEA',480,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CER-009','CERDO','CARNE',520,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CER-010','CERDO','AMBAS',500,'05/01/2021','10/06/2029');
    
    -- Inserts para Caballo
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CA-001','CABALLO','AMBAS',550,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CA-002','CABALLO','CARNE',530,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CA-003','CABALLO','LACTEA',520,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CA-004','CABALLO','AMBAS',510,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CA-005','CABALLO','LACTEA',500,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CA-006','CABALLO','CARNE',520,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CA-007','CABALLO','AMBAS',540,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CA-008','CABALLO','LACTEA',510,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CA-009','CABALLO','CARNE',540,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CA-010','CABALLO','AMBAS',520,'05/01/2021','10/06/2029');
    
    
    -- Inserts para Gallina
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('G-001','GALLINA','AMBAS',500,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('G-002','GALLINA','CARNE',520,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('G-003','GALLINA','LACTEA',510,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('G-004','GALLINA','AMBAS',490,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('G-005','GALLINA','LACTEA',480,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('G-006','GALLINA','CARNE',500,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('G-007','GALLINA','AMBAS',510,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('G-008','GALLINA','LACTEA',480,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('G-009','GALLINA','CARNE',520,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('G-010','GALLINA','AMBAS',500,'05/01/2021','10/06/2029');
    
    -- Inserts para Oveja
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('O-001','OVEJA','AMBAS',450,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('O-002','OVEJA','CARNE',480,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('O-003','OVEJA','LACTEA',490,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('O-004','OVEJA','AMBAS',500,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('O-005','OVEJA','LACTEA',480,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('O-006','OVEJA','CARNE',520,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('O-007','OVEJA','AMBAS',510,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('O-008','OVEJA','LACTEA',480,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('O-009','OVEJA','CARNE',520,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('O-010','OVEJA','AMBAS',500,'05/01/2021','10/06/2029');
        
    -- Inserts para Cabra
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CAB-001','CABRA','AMBAS',480,'17/04/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CAB-002','CABRA','CARNE',500,'19/05/2020','22/08/2025');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CAB-003','CABRA','LACTEA',490,'21/06/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CAB-004','CABRA','AMBAS',510,'23/07/2020','30/09/2026');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CAB-005','CABRA','LACTEA',480,'25/08/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CAB-006','CABRA','CARNE',520,'27/09/2020','15/10/2027');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CAB-007','CABRA','AMBAS',510,'29/10/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CAB-008','CABRA','LACTEA',480,'01/11/2020','28/02/2028');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada) VALUES ('CAB-009','CABRA','CARNE',520,'03/12/2020');
        INSERT INTO Animal (CodAnimal, Tipo_Animal, Produccion, Peso, Fecha_llegada, Fecha_salida) VALUES ('CAB-010','CABRA','AMBAS',500,'03/12/2020', '03/12/2025');
        
--Insert TABLA TRABAJADOR:
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0001', 'Iker', 'Labairu', 'Lusarreta', 19, 1200, 'I', 'T');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0002', 'Javier', 'Rubio', 'Padilla', 19, 3500, 'F', 'M');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0003', 'Pedro', 'Martinez', 'Fernandez', 30, 1800, 'F', 'N');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0004', 'Ana', 'Sanchez', 'Gomez', 22, 1400, 'I', 'T');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0005', 'Javier', 'Gutierrez', 'Rodriguez', 27, 1600, 'T', 'M');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0006', 'Maria', 'Diaz', 'Perez', 24, 1450, 'I', 'T');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0007', 'David', 'Lopez', 'Garcia', 29, 1700, 'F', 'N');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0008', 'Laura', 'Fernendez', 'Hernandez', 26, 1550, 'T', 'M');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0009', 'Alejandro', 'Martin', 'Sanz', 23, 1350, 'I', 'N');
    INSERT INTO Trabajador (CodTrabajador, Nombre, Apellido1, Apellido2, Edad, Sueldo, Tipo_Contrato, Turno) VALUES ('0010', 'Lucia', 'Delgado', 'Ocana', 20, 1300, 'T', 'M');
    
--Inser TABLA GRANJAESCUELA:
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('03/12/2023', 'Irubide ', 65);    
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('13/10/2023', 'Catalina de FOIX', '80');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('07/09/2023', 'Camino de Santiago', '45');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('16/04/2023', 'I.E.S Zizur', '120');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('28/05/2023', 'Erreniega', '100');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('03/06/2023', 'ColeFlor', '70');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('22/12/2023', 'Larraona', '50');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('08/12/2023', 'Jesuitas', '95');
    INSERT INTO GranjaEscuela (Fecha, Colegio, Cantidad) VALUES ('28/02/2023', 'San Jorge', '130');

--Insert GRANJAESCUELA_TRABAJADOR:
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0001', '03/12/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0002', '13/10/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0003', '07/09/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0004', '16/04/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0005', '28/05/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0006', '03/06/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0007', '22/12/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0008', '08/12/2023');
    INSERT INTO GranjaEscuela_TRABAJADOR (CodTrabajador, Fecha) VALUES ('0009', '28/02/2023');
    
--Insert M_Animal
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0001', 'Limpiar Gallinero', 'VACA');
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0002', 'Ordenar Establo', 'CERDO');
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0003', 'Alimentar Caballos', 'CABALLO');
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0004', 'Cuidar Ovejas', 'GALLINA');
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0005', 'Orde ar Vacas', 'OVEJA');
    INSERT INTO M_Animal (CodTrabajador, Labor, Tipo_Animal) VALUES ('0006', 'Recolectar Huevos', 'CABRA');

--Insert M_Instalacion
    INSERT INTO M_Instalacion (CodTrabajador, Labor, Lugar) VALUES ('0007' , 'Atender clientes', 'Recepcion');
    INSERT INTO M_Instalacion (CodTrabajador, Labor, Lugar) VALUES ('0008', 'Control de Plagas', 'Almac n');
    INSERT INTO M_Instalacion (CodTrabajador, Labor, Lugar) VALUES ('0009', 'Riego de Cultivos', 'Campo');
    INSERT INTO M_Instalacion (CodTrabajador, Labor, Lugar) VALUES ('0010', 'Control de Calidad', 'Laboratorio');

    