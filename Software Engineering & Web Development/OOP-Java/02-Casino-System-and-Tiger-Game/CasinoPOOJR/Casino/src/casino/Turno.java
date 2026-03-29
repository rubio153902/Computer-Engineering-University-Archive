/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package casino;


public class Turno {
    private int resultado1, resultado2,Ganador;
    private boolean Tigre1,Tigre2;
    Dado Dado1 = new Dado();
    Dado Dado2 = new Dado();
    
    
    public int JugarTurno(Jugador JugadorA, Jugador JugadorB, int i){
         //Si JugadorA gana, devolvera 1, si pierde -1 y cero en caso de empate
        System.out.println("Turno "+ i);
        this.resultado1 = Ob_resultados(JugadorA.Ob_Nombre());
        this.resultado2 = Ob_resultados(JugadorB.Ob_Nombre());
        Tigre1 = JugadaOjosDeTigre(resultado1);
        Tigre2 = JugadaOjosDeTigre(resultado2);
        if((Tigre1 && Tigre2) || resultado1 == resultado2){
            System.out.println("Ha habido un empate en el turno ");
            this.Ganador = 0;
        }
        else if(resultado1>resultado2 || (Tigre1 && !Tigre2)){
            System.out.println("Jugador " + JugadorA.Ob_Nombre() + " gana el turno");
            this.Ganador = 1;
        }
        else if(resultado2>resultado1 || (!Tigre1 && Tigre2)){
            System.out.println("Jugador " + JugadorB.Ob_Nombre() + " gana el turno");
             this.Ganador = -1;
            
        }
        System.out.println();
        System.out.println();
        return this.Ganador;
    }       
    private int Ob_resultados(String nombre){
        int Rdado1,Rdado2;
        System.out.println("Juega " + nombre);
        Rdado1 = Dado1.tirarDado();
        System.out.println("El lanzamiento del primer dado es " + Rdado1);
        Rdado2 = Dado1.tirarDado();
        System.out.println("El lanzamiento del segundo dado es " + Rdado2);
        JugadaOjosDeTigre(Rdado1 + Rdado2);
        if(JugadaOjosDeTigre(Rdado1 + Rdado2)){
            System.out.println("Enhorabuena, has obtenido ojos de tigre");
        }
        else{
            System.out.println("El total de los dos lanzamientos es "+ (Rdado1 + Rdado2) );
        }
        return (Rdado1 + Rdado2);
       
    }
    
    private boolean JugadaOjosDeTigre(int resultado){ 
        return resultado == 2;
    }
}
