/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package OsoMultijugador;

/**
 *
 * @author alumno
 */

import Historico.*;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.io.ObjectOutputStream;
import static java.lang.Thread.interrupted;
import java.net.ServerSocket;
import java.net.Socket;
import java.net.SocketException;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.logging.Level;
import java.util.logging.Logger;
import juegodeloso.*;

public class MultiOsoServer extends Thread{
    public static void main(String[] args) {
        MultiOsoServer server = new MultiOsoServer(12001);
        server.start();
    }
    public final int filas = 3;
    public final int columnas = 3;
    public TableroSolitario tablero;
    public JuegoDelOso juegoOso;
    public Vista vista;
    public int[] osos;
    public String[] nombres;
    
    
    
    
    
    
    
    final int port;
    final List<ClientThread> clients = new LinkedList<>();
    
    public MultiOsoServer(int port) {
        this.port = port;
    }

    @Override
    public void run(){
        try( ServerSocket serverSocket = new ServerSocket(port); ){
        System.out.println("Started server on port " + port);
            // repeatedly wait for connections
            this.tablero = new TableroSolitario(filas,columnas);
            this.tablero.inicializaTablero();
            this.juegoOso = new JuegoDelOso(tablero);
            this.vista = new Vista();
            this.osos = new int[2];
            this.nombres = new String[2];
            ClientThread clientThread = null;
            for (int i = 0; i < 2; i++) {
                Socket clientSocket = serverSocket.accept();
                clientThread = new ClientThread(clients, clientSocket, i, osos, nombres);
                clientThread.start();
            }
            
            
            
            
            
        }catch(Exception ex){
            ex.printStackTrace();
        }
    }
    
    public class ClientThread extends Thread{
        final List<ClientThread> clients;
        final Socket socket;
        ObjectOutputStream outOso;
        final int numCliente;
        int[] osos;
        String[] nombres;

        public ClientThread(List<ClientThread> clients, Socket socket, int numCliente, int[] osos, String[] nombres) {
            this.clients = clients;
            this.socket = socket;
            this.numCliente = numCliente;
            this.osos = osos;
            this.osos[0] = 0;
            this.osos[1] = 0;
            
            this.nombres = nombres;
            
            
        }
        
        //only one thread at the time can send messages through the socket
        synchronized public void sendMsg(Object jugada){
            
            
            try {
                outOso.writeObject(jugada);
            } catch (IOException ex) {
                Logger.getLogger(MultiOsoServer.class.getName()).log(Level.SEVERE, null, ex);
            }
        }

        @Override
        public void run() {
            try {
                System.out.println("Connection from SERVER MULTIJUGADOR_OSO" + 
                        socket.getInetAddress() + ":" + socket.getPort());
                
                DataInputStream in = new DataInputStream(socket.getInputStream());
                outOso = new ObjectOutputStream(socket.getOutputStream());
                //now that we have managed to stablish proper connection, we add ourselve into the list
                synchronized (clients) { //we must sync because other clients may be iterating over it
                    clients.add(this);
                    outOso.writeObject(numCliente + "," +filas + "," + columnas);
                }
                //leo la primera linea
                String primeraLinea;
                nombres[numCliente] =  in.readUTF();
                
                
                String Jugada;
                while(!juegoOso.esFinal() && (Jugada = in.readUTF()) != null) {
                    
                        
                    //when we read a line we send it to the rest of the clients
                    synchronized (clients) { //other clients may be trying to add to the list
                        String jugada = Jugada;
                        String[] partes = jugada.split(",");
                        int filaClicado = Integer.parseInt(partes[0]);
                        int columnaClicado = Integer.parseInt(partes[1]);
                        String valor = partes[2].toUpperCase();
                        int numeroCliente = Integer.parseInt(partes[3]);
                        
                        boolean abandonado = false;
                        if(numeroCliente == -1){
                            abandonado = true;
                        }
                        boolean hayOso = false;
                        int[][] posOsos = new int[3][2];
                        
                        if(!abandonado){
                            juegoOso.tablero.ActualizaTablero(filaClicado, columnaClicado,  valor);
                            hayOso = juegoOso.CompruebaOsos(posOsos); 
                            EstadoDevuelto Estado = new EstadoDevuelto(numeroCliente, filaClicado, columnaClicado, valor, hayOso, posOsos, abandonado);



                            if(hayOso){
                                osos[numeroCliente] += 1;
                            }
                            System.out.println("");
                            System.out.println("Mi numero de cliente es: " + numeroCliente);
                            vista.imprimirJuego(juegoOso);
                            System.out.println("Jugador 1: " + osos[0]);
                            System.out.println("Jugador 2: " + osos[1]);
                            clients.forEach(c -> c.sendMsg( Estado));
                        }
                        
                        else{
                            clients.forEach(c -> c.sendMsg( new EstadoDevuelto(true ))); 
                         }
                        /*if(abandonado){
                            System.out.println("Client disconnected from SERVER MULTIJUGADOR_OSO abanndoned" + 
                        socket.getInetAddress() + ":" + socket.getPort());
                            this.socket.close();
                        }*/
                        
                        
                        

                    }
                }
                List<Usuario> usuarios = historico.leerHistorico();
                synchronized (usuarios) { //we must sync because other svs may be finishing their game also over it
                    System.out.println("LOL");
                    if(osos[0] != osos[1]){
                        String ganador = "ERROR";
                        
                        if(osos[0] > osos[1] && numCliente == 0){//que solo uno se escriba ganador y sea el mismo
                            ganador = nombres[0];
                        }
                        else if(osos[0] < osos[1] && numCliente == 1){
                            ganador = nombres[1];
                        }
                        
                        
                        
                        
                        Usuario.imprimeLista(usuarios);
                        System.out.println("");
                        System.out.println("");
                        boolean encontrado = false;
                        for(Usuario usuario : usuarios){
                            if(usuario.nombre.equals(ganador)){
                                usuario.victorias += 1;
                                encontrado = true;
                            }
                        }
                        if(!encontrado){
                            usuarios.add(new Usuario(ganador, 1));
                        }
                        Usuario.imprimeLista(usuarios);

                    }
                    historico.escribirHistorico(usuarios);
                }
                
                //partida acabada

            } catch (EOFException | SocketException sex) {
                System.out.println("Client disconnected from SERVER MULTIJUGADOR_OSO" + 
                        socket.getInetAddress() + ":" + socket.getPort());
            } catch(Exception ex){
                ex.printStackTrace();
            }finally { //we have finished or failed so let's close the socket and remove ourselves from the list
                try{ socket.close(); } catch(Exception ex){} //this will make sure that the socket closes
                synchronized (clients) {
                    clients.remove(this);
                }
            }
        }
        
        
    }
    

    
}