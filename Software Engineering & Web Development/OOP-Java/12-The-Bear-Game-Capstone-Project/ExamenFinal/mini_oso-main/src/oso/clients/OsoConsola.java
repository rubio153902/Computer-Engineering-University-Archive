/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package oso.clients;

import static java.lang.Thread.interrupted;
import java.net.Socket;
import java.util.Scanner;
import java.util.logging.Level;
import java.util.logging.Logger;
import oso.common.Jugada;
import oso.common.Tablero;
import oso.server.Jugador;
import oso.server.Puntos;
import oso.server.TuTurno;

/**
 *
 * @author alumno
 */
public class OsoConsola extends Thread{
    
    
    private final int nClient;
    private final String host;
    private final int port;
    private boolean miTurno;
    private int tuyos;
    private int otros;
    Scanner scanner;
    
    Jugador jugador;
    
    public OsoConsola(String host, int port) {
        this.host = host;
        this.port = port;
        nClient = 0;
        scanner = new Scanner(System.in);
    }
    
    public OsoConsola(String host, int port, int nClient) {
        this.host = host;
        this.port = port;
        this.nClient = nClient;
        scanner = new Scanner(System.in);
    }
    @Override
    public void run() {
        try {
            Socket socket = new Socket(host, port);
            jugador = new Jugador(socket);
            jugador.open();
            
            miTurno = false;
            
            Tablero tablero = jugador.leerTablero();
            tablero.imprimir();
            
            while(interrupted() == false){ //recepcion de mensajes
                Object msg = jugador.leerObjeto();
                if (msg instanceof TuTurno){
                    TuTurno turno = (TuTurno)msg;
                    Jugada jugadas = new Jugada(-1,-1,'a', false);
                    while(!tablero.puedo(jugadas)){
                        System.out.println("Intruduce la jugada que deseas realizar (fila,columna,O/S): ");
                        String Sjugada = scanner.nextLine();
                        if(validarJugada(Sjugada)){
                            jugadas.fromString(Sjugada);
                        }
                    }
                    jugador.mandarJugada(jugadas.getX(),jugadas.getY(), jugadas.getLetra(), false);
                    miTurno = true;
                }else if (msg instanceof Puntos){
                    Puntos puntos = (Puntos)msg;
                    actualizarPuntos(puntos.getTusPuntos(), puntos.getOtrosPuntos());
                }else if (msg instanceof Tablero){
                    tablero = (Tablero)msg;
                    System.out.println(this);
                    System.out.println("=========");
                    tablero.imprimir();
                    System.out.println("=========");
                    
                }else{
                    System.out.println("Mensaje no identificado " + msg.getClass().getName());
                }
            }
        } catch (Exception ex) {
            Logger.getLogger(ClienteOso.class.getName()).log(Level.SEVERE, null, ex);
        }finally{
            try{ jugador.close(); }catch(Exception ex){}
        }
        
    }
    
    
    void actualizarPuntos(int tuyos, int otros){
        this.tuyos = tuyos;
        this.otros = otros;
    }
    
    public static boolean validarJugada(String input) {
        // Verificar que la entrada tenga exactamente tres partes separadas por comas
        String[] parts = input.split(",");
        if (parts.length != 3) {
            return false;
        }

        // Verificar que las dos primeras partes sean enteros
        try {
            Integer.valueOf(parts[0].trim());
            Integer.valueOf(parts[1].trim());
        } catch (NumberFormatException e) {
            return false;
        }

        // Verificar que la tercera parte sea 'O' o 'S'
        String letra = parts[2].trim();
        
        if (letra.length() != 1 || (!letra.equals("O") && !letra.equals("S") && !letra.equals("o") && !letra.equals("s"))) {
            return false;
        }

        // Si todas las verificaciones pasan, la jugada es válida
        return true;
    }

    @Override
    public String toString() {
        if(nClient != 0){
            return "OsoConsola{" + nClient + '}';
        }
        return "OsoConsola{" +  '}';
    }
    
  
    
    public static void main(String[] args) {
        OsoConsola juegoRed = new OsoConsola("localhost", 12000);
        juegoRed.start();
    }
}
