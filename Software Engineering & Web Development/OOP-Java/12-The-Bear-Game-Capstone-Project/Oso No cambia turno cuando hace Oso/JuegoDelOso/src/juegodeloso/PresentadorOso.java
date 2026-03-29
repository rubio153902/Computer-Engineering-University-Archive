/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package juegodeloso;

/**
 *
 * @author alumno
 */
public class PresentadorOso {
    private Vista vista;
    private TableroSolitario tablero;
    private JuegoDelOso juegoOso;
    
    public void JuegoSolitarioOso(){
        this.vista = new Vista();
        int f = vista.pedirFilas();
        int c = vista.pedirColumnas();
        this.tablero = new TableroSolitario(f,c);
        this.tablero.inicializaTablero();
        this.juegoOso = new JuegoDelOso(tablero);
        String Jugada;
        this.vista.imprimirJuego(this.juegoOso);
        
        while(!this.juegoOso.esFinal()){
            do{
                Jugada = vista.pedirJugada();
            }while(!this.juegoOso.esJugadaCorrecta(Jugada));
            this.juegoOso.aplicaJugada(Jugada);
            this.vista.imprimirJuego(this.juegoOso);
        }
        

        
    }
    
}
