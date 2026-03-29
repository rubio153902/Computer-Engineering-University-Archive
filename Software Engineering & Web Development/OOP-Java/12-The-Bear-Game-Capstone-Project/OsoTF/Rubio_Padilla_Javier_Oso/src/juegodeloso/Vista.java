/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package juegodeloso;

import java.util.Scanner;

/**
 *
 * @author alumno
 */
public class Vista implements ITVista{
    Scanner scanner = new Scanner(System.in);
    @Override
    public int pedirFilas() {
        int filas = -1;
        do{
            System.out.println("");
            System.out.println("Introduce el numero de FILAS del tablero");
            System.out.print("El tablero debe cumplir una estructura como minimo 3x3 y como maximo 5x6: ");
            filas = this.scanner.nextInt();
            scanner.nextLine();// Elimina salto de linea
        }while(filas < 3 || filas > 5);
        return filas;
    }

    @Override
    public int pedirColumnas() {
        int columnas = -1;
        do{
            System.out.println("");
            System.out.println("Introduce el numero de COLUMNAS del tablero.");
            System.out.print("El tablero debe cumplir una estructura como minimo 3x3 y como maximo 5x6: ");
            
            columnas = this.scanner.nextInt();
            scanner.nextLine();// Elimina salto de linea
        }while(columnas < 3 || columnas > 6);
        return columnas;
    }
    
    @Override
    public void imprimirTablero(TableroSolitario tablero){
        System.out.println(tablero);
    }
    
    public void imprimirJuego(JuegoDelOso juego){
        System.out.println("Osos: " + juego.getOsos());
        System.out.println(juego.getTablero());
        
    }
    
    @Override
    public String pedirJugada(){
        String Jugada;
        System.out.print("Introduce tu jugada: ");
        Jugada = scanner.nextLine();
        System.out.println("");
        return Jugada;
    }
    

}
