function conjuntos = construirConjuntos(X)
    atributos = ["Ra", "Rb", "Rc", "Rd"];
    conjs = ["A", "B", "C", "D"];
    Rs = round(X, 1);
   
    for i = 1:size(Rs,2)
        
        Ri = round(min(Rs(:, i)):0.1:max(Rs(:, i)), 1);
        conjuntos.(atributos(i)) = Ri;
    
        minimo_i = min(Ri);
        maximo_i = max(Ri);
        media_i = (minimo_i + maximo_i) / 2;

        
        % Creacion de conjuntos difusos usando trimf
        I1 = trimf(Ri, [minimo_i, minimo_i, media_i]);
        I2 = trimf(Ri, [minimo_i, media_i, maximo_i]);
        I3 = trimf(Ri, [media_i, maximo_i, maximo_i]);


        % Creacion de conjuntos difusos usando trapmf
        % un_tercio_i = minimo_i + ((maximo_i - minimo_i) / 3);
        % dos_tercios_i = maximo_i - ((maximo_i - minimo_i)/ 3);
        % I1 = trapmf(Ri, [minimo_i, minimo_i, minimo_i,un_tercio_i]);
        % I2 = trapmf(Ri, [minimo_i, un_tercio_i,dos_tercios_i, maximo_i]);
        % I3 = trapmf(Ri, [dos_tercios_i, maximo_i, maximo_i, maximo_i]);
        conjuntos.(conjs(i)) = [I1; I2; I3];
   
end
