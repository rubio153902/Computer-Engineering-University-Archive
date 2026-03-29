/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package juegodeloso;

/**
 *
 * @author alumno
 */
public class JuegoDelOso extends Juego{

    /**
     * @author alumno
     * @param tablero
     */
    private int Osos;
    public JuegoDelOso(TableroSolitario tablero){
        super(tablero);
        this.Osos = 0;
    }

    @Override
    public void aplicaJugada(String jugada) {
        String[] partes = jugada.split(",");
        int filaIntroducida = Integer.parseInt(partes[0]);
        int columnaIntroducida = Integer.parseInt(partes[1]);
        String strIntroducido = partes[2].toUpperCase();
        
        this.tablero.ActualizaTablero(filaIntroducida, columnaIntroducida,  strIntroducido);
        if(this.CompruebaOsos()){
            this.SumaOso();
        }

    }
    
    @Override
    public boolean esJugadaCorrecta(String jugada){
        String[] partes = jugada.split(",");
        if(partes.length != 3){
            return false;
        }
        try{
            int filaIntroducida = Integer.parseInt(partes[0]);
            int columnaIntroducida = Integer.parseInt(partes[1]);
            if(filaIntroducida > super.tablero.getFilas() - 1 || filaIntroducida < 0){
                System.out.println("ERROR: dimension de la fila incorrecto. Introduce otra jugada");
                return false;
            }
            if(columnaIntroducida > super.tablero.getColumnas() - 1 || columnaIntroducida < 0){
                System.out.println("ERROR: dimension de la columna incorrecto. Introduce otra jugada");
                return false;
            }
            if(super.tablero.EsEspacioOcupado(filaIntroducida, columnaIntroducida)){
                System.out.println("ERROR: Espacio ocupado anteriormente. Introduce otra jugada");
                return false;
            }
            if(!"S".equals(partes[2]) && !"O".equals(partes[2]) && !"s".equals(partes[2]) && !"o".equals(partes[2])){
                System.out.println("ERROR: La letra no es permitida(letra{S,O}). Introduce otra jugada");
                return false;
            }
        }catch(NumberFormatException nfe){
            //No se ha introducido la cadena en el formato correctoletra{S,O}
            System.out.println("ERROR: Cadena escrita en formato incorrecto, solo admite numero,numero,letra{S,O}" + nfe);
            return false;
        }
        
        
        return true;
    }
    
    
    
    
    public int[][] getCasillas(){
       int[][] gil = {{0,0}}; 
       return gil;
    }
    
    public boolean CompruebaOsos(){
        
        for (int i = 0; i < this.tablero.getFilas(); i++) {
            for (int j = 0; j < this.tablero.getColumnas(); j++) {
                
                if("S".equals(this.tablero.tableroLetras[i][j])){
                    if(this.tablero.esPosible(i+1, j) && this.tablero.esPosible(i-1, j)){//Comprobar en vertical
                        if("O".equals(this.tablero.tableroLetras[i+1][j]) && "O".equals(this.tablero.tableroLetras[i-1][j])
                                && !this.tablero.tableBooleano[i+1][j] && !this.tablero.tableBooleano[i-1][j] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i+1][j] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            this.tablero.tableBooleano[i-1][j] = true;
                            return true;
                        }
                    }
                    
                    if(this.tablero.esPosible(i, j+1) && this.tablero.esPosible(i, j-1)){//Comprobar en horizontal
                        if("O".equals(this.tablero.tableroLetras[i][j+1]) && "O".equals(this.tablero.tableroLetras[i][j-1])
                                && !this.tablero.tableBooleano[i][j+1] && !this.tablero.tableBooleano[i][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i][j+1] = true;
                            this.tablero.tableBooleano[i][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            return true;
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i+1, j+1) && this.tablero.esPosible(i-1, j-1)){//Comprobar en diagonal
                        if("O".equals(this.tablero.tableroLetras[i+1][j+1]) && "O".equals(this.tablero.tableroLetras[i-1][j-1])
                                && !this.tablero.tableBooleano[i+1][j+1] && !this.tablero.tableBooleano[i-1][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i+1][j+1] = true;
                            this.tablero.tableBooleano[i-1][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            return true;
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i-1, j+1) && this.tablero.esPosible(i+1, j-1)){//Comprobar en diagonal inversa
                        if("O".equals(this.tablero.tableroLetras[i-1][j+1]) && "O".equals(this.tablero.tableroLetras[i+1][j-1])
                                && !this.tablero.tableBooleano[i-1][j+1] && !this.tablero.tableBooleano[i+1][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i-1][j+1] = true;
                            this.tablero.tableBooleano[i+1][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            return true;
                        }
                    }
                }
                
                
            }
        }
        return false;
    }
    
    public boolean CompruebaOsos(int[][] posOso){
        
        for (int i = 0; i < this.tablero.getFilas(); i++) {
            for (int j = 0; j < this.tablero.getColumnas(); j++) {
                
                if("S".equals(this.tablero.tableroLetras[i][j])){
                    if(this.tablero.esPosible(i+1, j) && this.tablero.esPosible(i-1, j)){//Comprobar en vertical
                        if("O".equals(this.tablero.tableroLetras[i+1][j]) && "O".equals(this.tablero.tableroLetras[i-1][j])
                                && !this.tablero.tableBooleano[i+1][j] && !this.tablero.tableBooleano[i-1][j] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i+1][j] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            this.tablero.tableBooleano[i-1][j] = true;
                            posOso[0][0] = i;
                            posOso[0][1] = j;
                            
                            posOso[1][0] = i+1;
                            posOso[1][1] = j;
                            
                            posOso[2][0] = i-1;
                            posOso[2][1] = j;
                            return true;
                        }
                    }
                    
                    if(this.tablero.esPosible(i, j+1) && this.tablero.esPosible(i, j-1)){//Comprobar en horizontal
                        if("O".equals(this.tablero.tableroLetras[i][j+1]) && "O".equals(this.tablero.tableroLetras[i][j-1])
                                && !this.tablero.tableBooleano[i][j+1] && !this.tablero.tableBooleano[i][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i][j+1] = true;
                            this.tablero.tableBooleano[i][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            
                            posOso[0][0] = i;
                            posOso[0][1] = j;
                            
                            posOso[1][0] = i;
                            posOso[1][1] = j+1;
                            
                            posOso[2][0] = i;
                            posOso[2][1] = j-1;
                            
                            return true;
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i+1, j+1) && this.tablero.esPosible(i-1, j-1)){//Comprobar en diagonal
                        if("O".equals(this.tablero.tableroLetras[i+1][j+1]) && "O".equals(this.tablero.tableroLetras[i-1][j-1])
                                && !this.tablero.tableBooleano[i+1][j+1] && !this.tablero.tableBooleano[i-1][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i+1][j+1] = true;
                            this.tablero.tableBooleano[i-1][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            posOso[0][0] = i;
                            posOso[0][1] = j;
                            
                            posOso[1][0] = i+1;
                            posOso[1][1] = j+1;
                            
                            posOso[2][0] = i-1;
                            posOso[2][1] = j-1;
                            return true;
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i-1, j+1) && this.tablero.esPosible(i+1, j-1)){//Comprobar en diagonal inversa
                        if("O".equals(this.tablero.tableroLetras[i-1][j+1]) && "O".equals(this.tablero.tableroLetras[i+1][j-1])
                                && !this.tablero.tableBooleano[i-1][j+1] && !this.tablero.tableBooleano[i+1][j-1] && !this.tablero.tableBooleano[i][j]){
                            this.tablero.tableBooleano[i-1][j+1] = true;
                            this.tablero.tableBooleano[i+1][j-1] = true;
                            this.tablero.tableBooleano[i][j] = true;
                            posOso[0][0] = i;
                            posOso[0][1] = j;
                            
                            posOso[1][0] = i+1;
                            posOso[1][1] = j-1;
                            
                            posOso[2][0] = i-1;
                            posOso[2][1] = j+1;
                            return true;
                        }
                    }
                }
                
                
            }
        }
        return false;
    }
    
    private void SumaOso() {
        this.Osos += 1;
    }

    public int getOsos() {
        return Osos;
    }

    
    
    @Override
    public boolean esFinal() {
        for (int i = 0; i < this.tablero.getFilas(); i++) {
            for (int j = 0; j < this.tablero.getColumnas(); j++) {
                if(" ".equals(this.tablero.tableroLetras[i][j])){
                    return false;
                }
            }
        }
        return true;
    }
    
  
    
}
