/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package JuegoDelOsoMain;

import java.util.Scanner;

/**
 *
 * @author alumno
 */
public class VistaMain {
    Scanner scanner = new Scanner(System.in);
    public int pedirTipoDeJugadorAIniciar() {
        int añadir = -1;
        do{
            System.out.println("");
            System.out.println("Introduce si quieres añadir un BOT o un GUI cliente con configuracion ");
            System.out.print("Si quiere añadir un bot introduzca: 0\nSi quiere añadir una gui cliente introduzca:1");
            añadir = this.scanner.nextInt();
            scanner.nextLine();// Elimina salto de linea
        }while(añadir < 0 || añadir > 1);
        return añadir;
    }
}
