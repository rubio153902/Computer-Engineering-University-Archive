/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package casino;

import java.util.Scanner;

/**
 *
 * @author alumno
 */
public class Partida {
    private Jugador Jugador1;
    private Jugador Jugador2;
    
    
    public void AsignarNombre() {
       Scanner scan = new Scanner(System.in);
       String nombreJugador;
       System.out.print("Nombre de Jugador: ");
       nombreJugador = scan.next();
       this.Jugador1 = new Jugador(nombreJugador);
       System.out.print("Nombre de Jugador: ");
       nombreJugador = scan.next();
       this.Jugador2 = new Jugador(nombreJugador);
    }
    public void JugarPartida(){
        int i,Ganador = 0;
        Turno[] Turnos = new Turno[5];
        for(i=0;i<5;i+=1){
            Turnos[i] = new Turno();
            Ganador += Turnos[i].JugarTurno(this.Jugador1, this.Jugador2,i+1);
            
        }
        
        if(Ganador>0){
            System.out.println("El jugador " + Jugador1.Ob_Nombre() + " ha ganado la partida");
        }
        else if(Ganador<0){
            System.out.println("El jugador " + Jugador2.Ob_Nombre() + " ha ganado la partida");
        }
        else{
            System.out.println("Ha habido un empate en la partida!!");
        }
        
    }
    
}
