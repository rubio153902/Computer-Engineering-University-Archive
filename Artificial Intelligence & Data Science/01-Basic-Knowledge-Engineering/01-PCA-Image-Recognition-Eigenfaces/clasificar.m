function accuracy = clasificar(nuevaBase, media, prototipos, X, Y)
    R = zeros((size(X,1)*size(X,2)),size(Y, 1));
    
    for i = 1 : size(X, 4)
        R(:,i) = reshape(X(:,:,1,i),[],1);
    end
    distancias = zeros(size(X, 4),size(prototipos, 2));
    w = nuevaBase.' * (R-media);
    
    for i = 1 : size(prototipos, 2)
        distancias(:, i) = sum((w-prototipos(:, i)).^2);
    end
    
    [~, Indices] = min(distancias,[], 2);
    
    clases = unique(Y)';
    Indices = clases(Indices);
    
    
    aciertos = sum(Indices' == Y);
    
    accuracy = (aciertos / size(Y,1))*100;

end