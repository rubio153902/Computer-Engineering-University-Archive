function [media, A, nuevaBase] = aprendeBase(X)
    R = zeros((size(X,1)*size(X,2)),length(X));

    for i = 1 : length(X)
        R(:,i) = reshape(X(:,:,1,i),[],1);
    end
    
    media = mean(R, 2);
    
    A = R-media;
    
    C = A.' * A;
    
    [v,u] = eig(C);
    
    nuevaBase = zeros((size(X,1)*size(X,2)),length(X));
    
    %ui = diag(u);
    %nuevaBase = (1./(ui.^0.5)) .* A * v;
    
    for i = 1 : length(v)
        nuevaBase(:,i) = (1/sqrt(u(i,i))) * A * v(:,i);
    end

end