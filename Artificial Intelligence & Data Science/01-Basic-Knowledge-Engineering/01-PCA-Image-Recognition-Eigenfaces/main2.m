function accuracy = main2(a, b , imagenes)
    
    trainImagesFile = 'train-images.idx3-ubyte';
    trainLabelsFile = 'train-labels.idx1-ubyte';
    testImagesFile = 't10k-images.idx3-ubyte';
    testLabelsFile = 't10k-labels.idx1-ubyte';
    XTrain = processImagesMNIST(trainImagesFile); 
    YTrain = processLabelsMNIST(trainLabelsFile);
    XTest = processImagesMNIST(testImagesFile);
    YTest = processLabelsMNIST(testLabelsFile);
    im_lim = imagenes;
    train_lim = int32(im_lim*a);
    test_lim = int32(im_lim*b);
    classes = 0:9;
    [XTrain, YTrain] = get_n_samples_per_class(XTrain, YTrain, train_lim/length(classes));
    [XTest, YTest] = get_n_samples_per_class(XTest, YTest, test_lim/length(classes));
    YTrain = grp2idx(YTrain) - 1;
    YTest = grp2idx(YTest) - 1;
    [XTrain, YTrain] = filter_classes(XTrain, YTrain, classes);
    [XTest, YTest] = filter_classes(XTest, YTest, classes);
    [YTrain, args_train] = sort(YTrain);
    [YTest, args_test] = sort(YTest);
    XTrain = XTrain(:,:,:,args_train);
    XTest = XTest(:,:,:,args_test);




    [media, A, nuevaBase] = aprendeBase(XTrain);

    w = nuevaBase.' * A;
    
    prototipos = creaPrototipos(w, YTrain);
    
    accuracy = clasificar(nuevaBase, media, prototipos, XTest, YTest);
end