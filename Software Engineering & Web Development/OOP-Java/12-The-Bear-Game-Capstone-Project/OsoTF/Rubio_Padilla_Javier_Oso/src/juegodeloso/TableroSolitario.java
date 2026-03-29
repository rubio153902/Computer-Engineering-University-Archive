/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package juegodeloso;

/**
 *
 * @author alumno
 */
public class TableroSolitario implements Tableros{
    private int filas;
    private int columnas;
    public String[][] tableroLetras;
    public boolean[][] tableBooleano;

    public TableroSolitario(int filas, int columnas) {
        this.filas = filas;
        this.columnas = columnas;
        this.tableroLetras = new String[filas][columnas];
        this.tableBooleano = new boolean[filas][columnas];
    }
    
    @Override
    public void inicializaTablero() {
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                this.tableroLetras[i][j] = " ";
                this.tableBooleano[i][j] = false;
            }
            
        }
    }
    @Override
    public boolean esPosible(int i, int j){
        return i>=0 && j>=0 && i<this.filas && j<this.columnas;
    }
    public boolean EsEspacioOcupado(int filaIntroducida, int columnaIntroducida){
        if(" ".equals(tableroLetras[filaIntroducida][columnaIntroducida])){
            return false;
        }
        
        return true;
    }
    
    public void ActualizaTablero(int filaIntroducida, int columnaIntroducida, String strIntroducido){
        this.tableroLetras[filaIntroducida][columnaIntroducida] = strIntroducido;
    }
    

    public boolean MovimientoLegal(int fila, int columna){
        if(fila > this.filas - 1 || fila < 0){
            return false;
        }
        if(columna > this.columnas - 1 || columna < 0){
            return false;
        }
        return true;
    }
    public int getFilas() {
        return filas;
    }

    public int getColumnas() {
        return columnas;
    }

    public String[][] getTable() {
        return tableroLetras;
    }
    
    
    @Override
    public String toString(){
        String Linea;
        String LineaCompleta;
        LineaCompleta = "---------Tablero---------\n";
        for (int i = 0; i < this.filas; i++) {
            for (int j = 0; j < this.columnas; j++) {
                LineaCompleta = LineaCompleta + "[" +tableroLetras[i][j] + "] ";
            }
            LineaCompleta = LineaCompleta + "\n";
        }
        LineaCompleta = LineaCompleta + "-------------------------";
        return LineaCompleta;
    }
}
