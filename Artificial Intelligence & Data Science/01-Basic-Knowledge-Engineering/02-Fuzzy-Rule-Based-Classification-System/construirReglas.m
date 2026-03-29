function reglas = construirReglas(X, Y, conjuntos)
    reglas = zeros(size(X,1), 6);
    
    for i = 1:size(reglas, 1)
        valorA = X(i, 1);
        valorB = X(i, 2);
        valorC = X(i, 3);
        valorD = X(i, 4);
        
        indices_a = find(conjuntos.Ra == valorA);
        pertenenciasA = conjuntos.A(:, indices_a);
        [mayorA, indiceA] = max(pertenenciasA);

        indices_b = find(conjuntos.Rb == valorB);
        pertenenciasB = conjuntos.B(:, indices_b);
        [mayorB, indiceB] = max(pertenenciasB);

        indices_c = find(conjuntos.Rc == valorC);
        pertenenciasC = conjuntos.C(:, indices_c);
        [mayorC, indiceC] = max(pertenenciasC);

        indices_d = find(conjuntos.Rd == valorD);
        pertenenciasD = conjuntos.D(:, indices_d);
        [mayorD, indiceD] = max(pertenenciasD);


        % min([mayorA, mayorB, mayorC, mayorD]); %MINIMO
        % mayorA * mayorB * mayorC * mayorD; %PRODUCTO
        Tnorma =  mayorA * mayorB * mayorC * mayorD;

        nuevaRegla = [indiceA, indiceB, indiceC, indiceD, Tnorma, Y(1, i)];


        %A partir de aqui, si la regla esta todas las quen sean iguales a
        %ella actualizan su valor al maximo de la 5 columna (para luego
        %hacer unique y quitar duplicados
        
        %Si la regla no estaba solo se aniade
        esta_presente = ismember(reglas(:, [1:4, 6]), nuevaRegla([1:4, 6]), 'rows');
        
        if any(esta_presente)
            % Actualiza el valor maximo a todas las filas que tengan las 4
            % columnas iguales
            x = find(esta_presente);
            reglas(x, 5) = max(reglas(x, 5), nuevaRegla(5));
        else
            % Agrega la nueva regla si no existe aun esta regla
            reglas(i, :) = nuevaRegla;
        end
    end
    % Elimina filas con ceros
    reglas(all(reglas == 0, 2), :) = [];
    
    %Lenjuage natural
    etiqueta = ["Bajo", "Medio", "Alto"]
    for i = 1:size(reglas, 1)
        Largo_Sepalo = etiqueta(reglas(i,1));
        Ancho_Sepalo = etiqueta(reglas(i,2));
        Largo_Petalo = etiqueta(reglas(i,3));
        Ancho_Petalo = etiqueta(reglas(i,4));

        fprintf("IF Largo Sepalo IS %s AND Ancho Sepalo IS %s AND Largo Petalo IS %s AND Ancho Petalo IS %s THEN Clase %d con Certeza = %d", Largo_Sepalo,Ancho_Sepalo,Largo_Petalo,Ancho_Petalo,reglas(i, 6),reglas(i, 5));
        fprintf("\n");
    end
end