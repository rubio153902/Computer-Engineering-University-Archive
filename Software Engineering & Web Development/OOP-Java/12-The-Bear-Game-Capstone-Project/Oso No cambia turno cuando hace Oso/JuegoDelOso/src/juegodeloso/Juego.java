/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package juegodeloso;

/**
 *
 * @author alumno
 */
public abstract class Juego {
    
    public TableroSolitario tablero;
    public Juego(TableroSolitario tablero){
        this.tablero = tablero;
    }
    public abstract void aplicaJugada(String jugada);
    public abstract boolean esJugadaCorrecta(String jugada);
    public abstract boolean esFinal();

    public TableroSolitario getTablero() {
        return tablero;
    }
    
    
}
