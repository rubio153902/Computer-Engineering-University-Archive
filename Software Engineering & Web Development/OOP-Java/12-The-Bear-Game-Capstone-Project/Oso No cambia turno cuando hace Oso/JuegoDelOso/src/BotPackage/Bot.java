/* OLE OLE OLE
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package BotPackage;

import ChatEnRed.ChatForm;
import GUI_Solitario.JuegoOsoLogicaGUI;
import GUI_Solitario.TableroSolitarioGUI;
import OsoMultijugador.EstadoDevuelto;
import java.awt.Color;
import java.awt.event.ActionListener;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.net.Socket;
import java.util.Random;
import java.util.logging.Level;
import java.util.logging.Logger;
import javax.swing.JOptionPane;
import juegodeloso.JuegoDelOso;
import juegodeloso.TableroSolitario;
import juegodeloso.Vista;
import multijugadorConConfig.ClienteConConfig;

/**
 *
 * @author alumno
 */
public final class Bot extends Thread{
    
    public String nombre = "";
    public Vista vista;
    public String hostAddrOso = "127.0.0.1";
    public int portOso = 12001;
    Socket socketOso;
    ObjectInputStream inOso;
    DataOutputStream outOso;
    int numCliente;
    int OsosPropios = 0;
    int OsosRivales = 0;
    
    public TableroSolitario tablero;
    public JuegoDelOso juegoOso;
    
    int filasTablero;
    int columnasTablero;
    
    int filaRandom;
    int columnaRandom;
    String valorRandom;
    Random random;
    
    Bot.ClientOso clienteOso;
   

    public Bot() {
        random = new Random();
        this.vista = new Vista();
        conectarOsoServer();
        
    }
    public static void main(String[] args) {
        new Bot();
        
    }
    public String jugadaBot(){
        String jugada;
        do{
            filaRandom = random.nextInt(filasTablero);
            columnaRandom = random.nextInt(columnasTablero);
            int valorR = random.nextInt(2);
            if(valorR == 0){
                valorRandom = "S";
            }
            else{
                valorRandom = "O";
            }
            jugada = filaRandom + "," + columnaRandom + "," + valorRandom ;
        }while(!juegoOso.esJugadaCorrecta(jugada));
        
        return jugada + "," + numCliente;
    }
    
    
    public void conectarOsoServer(){
        try {
            this.socketOso = new Socket(hostAddrOso, portOso);
            this.inOso = new ObjectInputStream(socketOso.getInputStream());
            this.outOso = new DataOutputStream(socketOso.getOutputStream());
      
        } catch (IOException ex) {
            JOptionPane.showMessageDialog(null, "ERROR servidor Oso no lanzado en esa direccion o conexion rehusada.", "Error", JOptionPane.ERROR_MESSAGE);
            
            Logger.getLogger(ChatForm.class.getName()).log(Level.SEVERE, null, ex);
            System.exit(0);
        }
        this.clienteOso = new Bot.ClientOso();
        this.clienteOso.start();
    }
    
    
    
    
    
    
    
    private class ClientOso extends Thread{
// . . .
        
        public void run(){
            try {
                
                String line;
                line = (String)inOso.readObject();
                String[] partes = line.split(",");
                numCliente = Integer.parseInt(partes[0]);
                filasTablero = Integer.parseInt(partes[1]);
                columnasTablero = Integer.parseInt(partes[2]);
                
                outOso.writeUTF(nombre);//(nombre + hayBot);
                outOso.flush();
                
                
                tablero = new TableroSolitario(filasTablero, columnasTablero);
                juegoOso = new JuegoDelOso(tablero);
                tablero.inicializaTablero();
                if(numCliente == 1){
                    //JuegoOso.deshabilitarTablero(); QUITARLE EL TURNO AL BOTARDO
                    try {
                        outOso.writeUTF( jugadaBot() );
                        outOso.flush();
                    } catch (IOException ex) {
                        Logger.getLogger(ClienteConConfig.class.getName()).log(Level.SEVERE, null, ex);
                    }
                }
                int i;
                int j;
                EstadoDevuelto Estado;
                while(((Estado = (EstadoDevuelto)inOso.readObject()) != null)){
                    // este código tiene acceso a los JComponents del JFrame
                    if(Estado.haAbandonado){
                        System.exit(0);
                    }
                    else{
                        i = Estado.filaClicado;
                        j = Estado.columnaClicado;

                        if(Estado.hayOso){
                            if(numCliente == Estado.numCliente){
                                OsosPropios += 1;
                            }
                            else{
                                OsosRivales += 1;
                            }
                        }
                        String jugada = Estado.filaClicado + "," + Estado.columnaClicado + "," + Estado.valorClicado;
                        juegoOso.aplicaJugada(jugada);
                        vista.imprimirJuego(juegoOso);
                        System.out.println("Jugador 1: " + OsosPropios);
                        System.out.println("Jugador 2: " + OsosRivales);
                        revisarReiniciarPartida();
                        if(numCliente != Estado.numCliente){
                            //JuegoOso.habilitarTablero(); DARLE EL TURNO AL BOTARDO
                            try {
                                outOso.writeUTF( jugadaBot() );
                                outOso.flush();
                            } catch (IOException ex) {
                                Logger.getLogger(ClienteConConfig.class.getName()).log(Level.SEVERE, null, ex);
                            }
                        }
                    }

                    
                    
                    
                    
                    
                }
             
                
            } catch (IOException ex) {
                Logger.getLogger(ChatForm.class.getName()).log(Level.SEVERE, null, ex);
            } catch (ClassNotFoundException ex) {
                Logger.getLogger(ClienteConConfig.class.getName()).log(Level.SEVERE, null, ex);
            }
        }
        public void revisarReiniciarPartida(){
            if(juegoOso.esFinal()){
                    


                    System.exit(0);


                }
        }
    }
    
    
           
}
