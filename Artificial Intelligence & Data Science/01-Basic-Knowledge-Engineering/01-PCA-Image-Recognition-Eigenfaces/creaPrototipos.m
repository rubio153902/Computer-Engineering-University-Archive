function prototipos = creaPrototipos(w, Y)
    clases = unique(Y)';
    
    prototipos =  zeros(length(w),length(clases));
    
    for i = 1 : length(clases)
        indices = find(Y == clases(i)); %indices = YTrain == clases(i);
        
        prototipos(:,i) = mean(w(:,indices),2)';
        
    end

end
