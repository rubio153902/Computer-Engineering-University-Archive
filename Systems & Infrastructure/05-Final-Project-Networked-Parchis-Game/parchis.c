#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define TABLERO 28;
#define TAMPASILLO 2;

typedef struct ficha{
    int posicion;
    int final;
    bool estaEncasa;
    bool estaEnPasillo;
    bool estaEnSeguro;
    bool haGanado;
    bool estaEnBarrera;
    bool puedeEntrar;
    char color;
    int num; //para diferenciar fichas
} Ficha;

char color1 = 'A';
char color2 = 'R';
int cuentaseis = 0;

void inicializarFicha(Ficha *ficha,char color, int casillas,int num);
void mandarCasa(Ficha *ficha,int casillas);
int lanzar_dado();
bool alguna_en_casa(Ficha fichas[]);
bool mueve_ficha(int dado, int mover, Ficha fichas[],int casillas,Ficha fichasTotales[]);
void cambiarFicha(Ficha *ficha,int casillas,Ficha fichaseq[],Ficha fichas[],int mover);
bool hayBarrera(Ficha fichas[]);
bool caeEnBarrera(Ficha ficha,int num,Ficha fichas[]);
void buscaBarreras(Ficha fichas[],int barreras[]);
bool EstanCasaTodas(Ficha fichas[]);


int main (int argc, char* argv[]){
    int casillas = TABLERO;
    int mover;
    //Creacion de fichas
    Ficha fichasR[4];
    Ficha fichasA[4];
    Ficha fichas_total[8];

    for (int i = 0; i < 4; i++){
        Ficha ficha;
        inicializarFicha(&ficha,color1,casillas,i+1);
        fichasA[i] = ficha;
        fichas_total[i] = ficha;
    }
    for (int i = 0; i < 4; i++){
        Ficha ficha;
        inicializarFicha(&ficha,color2,casillas,i+1);
        fichasR[i] = ficha;
        fichas_total[i+4] = ficha;
    }

    for(int i = 0;i<4;i++){
        printf("pos:%d col:%c casa:%d  win:%d\n",fichasA[i].posicion,fichasA[i].color,fichasA[i].estaEncasa,fichasA[i].haGanado);
    }

    

    //Juguemos
    //Quiero  arrancarme la piel ha mordiscos en este punto
    while(1){
        printf("\n\nAZUL: \n");
        int dado = lanzar_dado();
        printf("Has sacado un %d, elige ficha a mover: ",dado);
        scanf("%d",&mover);
        mover = mover - 1;
        printf("%d\n",mover);
        while(!mueve_ficha(dado,mover,fichasA,28,fichas_total)){
            fflush(stdin);
            printf("elige otra main: ");
            scanf("%d",&mover);
            mover = mover - 1;
        }

        for(int i = 0;i<4;i++){
            printf("pos:%d fic:%d%c casa:%d  win:%d  fin:%d\n",fichasA[i].posicion,i+1,fichasA[i].color,fichasA[i].estaEncasa,fichasA[i].haGanado,fichasA[i].final);
        }

        printf("\n\nROJO: \n");
        dado = lanzar_dado();
        printf("Has sacado un %d, elige ficha a mover: ",dado);
        scanf("%d",&mover);
        mover = mover - 1;
        while(!mueve_ficha(dado,mover,fichasR,28,fichas_total)){
            fflush(stdin);
            printf("elige otra main: ");
            scanf("%d",&mover);
            mover = mover - 1;
        }
        for(int i = 0;i<4;i++){
            printf("pos:%d fic:%d%c casa:%d  win:%d fin:%d\n",fichasR[i].posicion,i+1,fichasR[i].color,fichasR[i].estaEncasa,fichasR[i].haGanado,fichasR[i].final);
        }

    } 



    printf("\n\n\n\n");
    return 0;
}




void inicializarFicha(Ficha *ficha,char color, int casillas,int num){
    ficha->estaEnPasillo = false;
    ficha->haGanado = false;
    ficha->estaEnBarrera = false;
    ficha->color = color;
    ficha->num = num;
    ficha->estaEncasa = true;
    ficha->posicion = -1; 
    ficha->puedeEntrar = false;
    if(color == 'X'){
        ficha->final = 28;
    }
    else if(color == 'A'){
        ficha->final = 21;
    }
    else if(color == 'R'){
        ficha->final = 14;
    }
    else{
        ficha->final = 7;
    }
}

void mandarCasa(Ficha *ficha,int casillas){
    ficha->estaEncasa = true;
    ficha->posicion = -1;
    ficha->puedeEntrar = false;
}

int lanzar_dado(){
    return (rand()%6+1);
}

bool alguna_en_casa(Ficha fichas[]){
    for (int i = 0; i < 4; i++){
        if(fichas[i].estaEncasa){
            return true;
        }
    }
    return false;    
}

bool mueve_ficha(int dado, int mover, Ficha fichas[],int casillas,Ficha fichasTotales[]){ //aqui hay que pasarle las fichas pq es una prueba, luego no hara falta pasarle por separado supongo, dios proveera
    
    if(fichas[mover].haGanado || caeEnBarrera(fichas[mover],dado,fichasTotales)){
        printf("NO SE PUEDE MOVER ESTA FICHA\n");
        return false;
    }


    else{
        if(dado == 5){
            cuentaseis = 0;
            if(alguna_en_casa(fichas)){
                
                if(fichas[mover].estaEncasa){
                    printf("SACANDO FICHA %c%d\n",fichas[mover].color,mover);
                    fichas[mover].estaEncasa = false;

                    if(fichas[mover].color == 'X'){
                        fichas[mover].posicion = 2;
                    }
                    else if(fichas[mover].color == 'A'){
                        fichas[mover].posicion = 23;
                    }
                    else if(fichas[mover].color == 'R'){
                        fichas[mover].posicion = 16;
                    }
                    else{
                        fichas[mover].posicion = 9;
                    }
                    return true;
                }

                else{
                    printf("HAY QUE MOVER UNA FICHA QUE ESTE EN CASA\n");
                    return false;
                }
            }
        }
        else if(dado == 6 && !fichas[mover].estaEncasa){
            cuentaseis +=1;
            if(!alguna_en_casa(fichas)){
                dado = 7;
            }
            if(cuentaseis == 3){
                    printf("FICHA PA CASA\n");
                    mandarCasa(&fichas[mover],casillas);

                    return true;
            }
            if(hayBarrera(fichas) && !fichas[mover].estaEnBarrera){
                cuentaseis -=1; //Realmente no se ha movido la ficha asi que no se actualiza, queda feo, hay q ponerlo mas chuli
                printf("HAY QUE MOVER ALGUNA QUE ESTE EN BARRERA");
                return false;
            }
            
        }
        if(!fichas[mover].estaEncasa){
            printf("moviendo %d manin\n",dado);
            fichas[mover].posicion += dado;
            if(fichas[mover].posicion > 28/*cambiar*/){
                fichas[mover].posicion -= casillas;
                fichas[mover].puedeEntrar = true;
                if(fichas[mover].posicion == 0){
                    fichas[mover].posicion == 1;
                }
            }
            cambiarFicha(&fichas[mover],casillas,fichas,fichasTotales,mover);
            if(dado!=6){
                cuentaseis = 0;
            }
            if(dado == 6 || dado == 7){
                printf("al sacar un 6 tiras de nuevo!!\n");
                dado = lanzar_dado();
                printf("Has sacado un %d, elige ficha a mover: ",dado);
                scanf("%d",&mover);
                mover = mover - 1;
                printf("%d\n",mover);
                while(!mueve_ficha(dado,mover,fichas,28,fichasTotales)){
                    fflush(stdin);
                    printf("elige otra 6 no todaas en casa y no la q mueves: ");
                    scanf("%d",&mover);
                    mover = mover - 1;//DIOS MIO CREO QUE YA HE ACABADO
                    //ME QUIERO ARRAANCAR LA POLLA A MORDISCOS
                }
                
            }
            return true;
        }
        else{
            if(!EstanCasaTodas(fichas)){
                printf("no se puede mover, esta en casa\n");
                if(dado == 6 || dado == 7){
                    printf("al sacar un 6 tiras de nuevo!!\n");
                    dado = lanzar_dado();
                    printf("Has sacado un %d, elige ficha a mover: ",dado);
                    scanf("%d",&mover);
                    mover = mover - 1;
                    printf("%d\n",mover);
                    while(!mueve_ficha(dado,mover,fichas,28,fichasTotales)){
                        fflush(stdin);
                        printf("elige otra: "); //funciona
                        scanf("%d",&mover);
                        mover = mover - 1;//DIOS MIO CREO QUE YA HE ACABADO
                        //ME QUIERO ARRAANCAR LA POLLA A MORDISCOS
                    }
                    
                }
                return false;
            }
            else{
                printf("no se saca porque no es 5\n");
                if(dado == 6 || dado == 7){
                    printf("al sacar un 6 tiras de nuevo!!\n");
                    dado = lanzar_dado();
                    printf("Has sacado un %d, elige ficha a mover: ",dado);
                    scanf("%d",&mover);
                    mover = mover - 1;
                    printf("%d\n",mover);
                    while(!mueve_ficha(dado,mover,fichas,28,fichasTotales)){
                        fflush(stdin);
                        printf("elige otra todas en casa: ");
                        scanf("%d",&mover);
                        mover = mover - 1;//DIOS MIO CREO QUE YA HE ACABADO
                        //ME QUIERO ARRAANCAR LA POLLA A MORDISCOS
                    }
                }
                return true;
            }
        }
    }
}

void cambiarFicha(Ficha *ficha,int casillas,Ficha fichaseq[],Ficha fichas[],int mover){//Aqui le pasas TODAS las fichas
    //esta funcion es para cambiar todos los booleanose de la ficha
    if(ficha->posicion >= ficha->final && ficha->puedeEntrar){
        printf("ENTRANDO FICHA %c%d",ficha->color,mover+1);
        ficha->estaEnPasillo = true;
        ficha->posicion -= ficha->final;
    }
    if(ficha->estaEnPasillo && ficha->posicion >= /*TAMPASILLO*/ 2){
        ficha->haGanado = true;
        printf("HAS GANADO CON UNA FICHA, SELECCIONES LA SIGUIENTE FICHA A MOVER: ");
        scanf("%d",&mover);
        mover = mover - 1;
        while(mueve_ficha(10,mover,fichaseq,28/*sustituir*/,fichas)){
            printf("SELECCIONE LA SIGUIENTE FICHA A MOVER: ");//esta idea de recursividad hasta que se logre el movimiento me gusta, la explorare mas alante si me apetece
            scanf("%d",&mover);
            mover = mover - 1;
        }
    }
    ficha->estaEnSeguro = (ficha->posicion == 2 || ficha->posicion == 5 || ficha->posicion == 7 || ficha->posicion == 9 || ficha->posicion == 12 || ficha->posicion == 14 || ficha->posicion == 16 || ficha->posicion == 19 || ficha->posicion == 21 || ficha->posicion == 23 || ficha->posicion == 26 || ficha->posicion == 28);
    if(ficha->estaEnBarrera){
        ficha->estaEnBarrera = false;//si mueves una que esta en barrera siempre va a dejar de estar en barrera
    }
    //checkear si cae en una casilla donde hay una ficha. No puede haber 2 pq eso se ha comprobado antes de esta funcion
    for(int i = 0; i < 16;i++){
        if(ficha->color != fichas[i].color || ficha->num != fichas[i].num){//Que no sea la misma ficha manin
            if(ficha->posicion == fichas[i].posicion){//voy subidisimo hoy lo acabo, rhlm es top albumes de la historia
                if(ficha->color == fichas[i].color || fichas[i].estaEnSeguro){//barrera, cambiar para tablero cambiable
                    ficha->estaEnBarrera = true;
                    fichas[i].estaEnBarrera = true;
                }
                else{//comes
                    mandarCasa(&fichas[i],28/*sustituir por numero de casillas, habra que pasarselo por funcion o algo*/);
                    while(mueve_ficha(20,mover,fichaseq,28/*sustituir*/,fichas)){
                        printf("HAS COMIDO, SELECCIONE LA SIGUIENTE FICHA A MOVER: ");//esta idea de recursividad hasta que se logre el movimiento me gusta, la explorare mas alante si me apetece
                        scanf("%d",&mover);
                        mover = mover - 1;
                    }
                }
            }
        }
    }

}

bool hayBarrera(Ficha fichas[]){
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < i; j++)
        {
            if(fichas[i].posicion!=-1 && fichas[i].posicion == fichas[j].posicion){
                return true;
            }
        }
        
    }
    return false;    
}

bool caeEnBarrera(Ficha ficha,int num,Ficha fichas[]){
    int barreras[8];
    buscaBarreras(fichas,barreras);
    /* for(int i = 0; i<8;i++){
        printf("bar:%d",barreras[i]);
    } */
    for (int i = 0; i < 8; i++){
        if(barreras[i] != -1 && ficha.posicion + num >= barreras[i] && barreras[i] != 0){
            return true;
        }
    }
    return false;
}

void buscaBarreras(Ficha fichas[],int barreras[8]){ //Aqui le tienes q pasar todas las fichas del juego
    int k = 0;
    for(int i = 0; i<8;i++){
        barreras[i] = -1;
    }
    //CAMBIAR
    for (int i = 0; i < 8; i++){
        for(int j = i+1; j < 8;j++){
            if(!fichas[i].estaEncasa && !fichas[i].estaEnPasillo && !fichas[i].haGanado && !fichas[j].estaEncasa && !fichas[j].estaEnPasillo && !fichas[j].haGanado && fichas[i].color == fichas[j].color && fichas[j].posicion != -1 && fichas[i].posicion != -1 && fichas[i].posicion == fichas[j].posicion){
                //en este punto me quiero suicidar, no se si las comprobaciones estan bien pero intuyo q si
                barreras[k] = fichas[i].posicion;
                //printf("tetas en k:%d, pos:%d ,i:%d,j:%d\n",k,fichas[i].posicion,i,j);
                k++;
            }
        }
    }
}

bool EstanCasaTodas(Ficha fichas[]){
    for(int p = 0;p<4;p++){
        if(!fichas[p].estaEncasa && !fichas[p].haGanado){
            return false;
        }
    }
    return true;
}
