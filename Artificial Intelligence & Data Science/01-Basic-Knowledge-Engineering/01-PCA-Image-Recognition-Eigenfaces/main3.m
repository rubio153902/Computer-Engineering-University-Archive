function accuracy = main3(a)
    % clear
    dataset = load('emnist-letters.mat');
    dataset = dataset.dataset;
    N_EX_TRAIN = a;
    XTr = reshape(dataset.train.images.', 28, 28, 1, []);
    YTr = dataset.train.labels;
    XTr = XTr(:,:,:,1:N_EX_TRAIN);
    YTr = YTr(1:N_EX_TRAIN);
    XTe = reshape(dataset.test.images.', 28, 28, 1, []);
    YTe = dataset.test.labels;
    XTe = XTe(:,:,:,1:100:20800);
    YTe = YTe(1:100:20800);
    % classes = [a,b];
    
                     % MOSTRAR LAS LETRAS CON SUS ETIQUETAS
    % figure;
    % LUnicas = unique(YTr);
    % imagsAMostrar = length(LUnicas);
    % numCols = min(imagsAMostrar, 10);
    % numRows = ceil(imagsAMostrar/numCols);
    % for i = 1: imagsAMostrar
    %     l = LUnicas(i);
    %     encontrar = find(YTr == l, 1);
    %     subplot(numRows,numCols,i);
    %     imshow(XTr(:,:,:,encontrar));
    %     title(['Etiqueta: ', num2str(l)]);
    % end
    % [XTr, YTr] = filter_classes(XTr, YTr, classes);
    % [XTe, YTe] = filter_classes(XTe, YTe, classes);
    

    [media, A, nuevaBase] = aprendeBase(XTr);

    w = nuevaBase.' * A;
    
    prototipos = creaPrototipos(w, YTr);
    
    accuracy = clasificar(nuevaBase, media, prototipos, XTe, YTe);
end