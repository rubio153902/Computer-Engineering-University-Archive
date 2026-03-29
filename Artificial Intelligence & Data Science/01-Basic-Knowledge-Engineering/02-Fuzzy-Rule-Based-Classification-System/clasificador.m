function [acc, MC] = clasificador(X, Y, reglas, conjuntos)
    MC = zeros(3,3);
    total = 0;
    correcto = 0;
    for i = 1: size(X, 1)
        %1. Calcular el grado de compatibilidad
        compatibilidad = zeros(size (reglas, 1));
        asociacion = zeros (size (reglas, 1), 2);
        for j = 1: size (reglas, 1)
            indicesRegla = reglas(j,:);

            indices_a = find(conjuntos.Ra == X(i,1));
            pertenenciasA = conjuntos.A(:, indices_a);
            valorA = pertenenciasA(indicesRegla(1));
        
            indices_b = find(conjuntos.Rb == X(i,2));
            pertenenciasB = conjuntos.B(:, indices_b);
            valorB = pertenenciasB(indicesRegla(2));
        
            indices_c = find(conjuntos.Rc == X(i,3));
            pertenenciasC = conjuntos.C(:, indices_c);
            valorC = pertenenciasC(indicesRegla(3));
        
            indices_d = find(conjuntos.Rd == X(i,4));
            pertenenciasD = conjuntos.D(:, indices_d);
            valorD = pertenenciasD(indicesRegla(4));
        
            compatibilidad(j) = valorA * valorB * valorC * valorD;
            %2. Calcular el grado de asociacion
            asociacion(j,1) = compatibilidad(j)*reglas(j,5);
            asociacion(j,2) = reglas(j,6);
        end
        %3. Calcular el grado de asociacion por clases
        asocClase1 = sum(asociacion(asociacion(:,2) == 1));
        asocClase2 = sum(asociacion(asociacion(:,2) == 2));
        asocClase3 = sum(asociacion(asociacion(:,2) == 3));
        
        f = find (asociacion(:, 1));
        totalClase1 = sum (asociacion(f, 2) == 1);
        totalClase2 = sum (asociacion(f, 2) == 2);
        totalClase3 = sum (asociacion(f, 2) == 3);
        
        asocClase = [asocClase1/totalClase1 asocClase2/totalClase2 asocClase3/totalClase3];

        %4. Clasificacion
        [m, indice] = max(asocClase);

        %5. Medir la clasificacion: medidas de evaluacion
        if (indice == Y(i))
            correcto = correcto +1;
        end
        total = total +1;
        MC(indice, Y(i)) = MC(indice, Y(i)) + 1;
        

    end
    acc = correcto/total;
    acc = round(acc*100,2);

end