package oso.server.nJugadores;

import oso.server.*;
import java.net.ServerSocket;
import java.net.Socket;


public class ServidorOsoNJugadores extends Thread{
    public final static int TABLERO_XDIM = 5, TABLERO_YDIM = 3;
    public final static int N_JUGADORES = 4;
    private Socket[] sockets;
    final int port;

    public ServidorOsoNJugadores(int serverPort) {
        this.port = serverPort;
        sockets = new Socket[N_JUGADORES];
    }

    @Override
    public void run() {
        try( ServerSocket serverSocket = new ServerSocket(port); ){
        System.out.println("Started server on port " + port);
            while( ! interrupted() ){
                for (int i = 0; i < N_JUGADORES; i++) {
                    sockets[i] = null;  
                }
                try{ //cada 2 clientes los metemos a una partida
                    for (int i = 0; i < N_JUGADORES; i++) {
                        sockets[i] = serverSocket.accept();
                    }
                    
                    PartidaNJugadores partida = new PartidaNJugadores(TABLERO_XDIM, TABLERO_YDIM, sockets);
                    partida.start();
                }catch(Exception ex){
                    ex.printStackTrace();
                    try{
                        for (int i = 0; i < N_JUGADORES; i++) {
                            sockets[i].close();
                        }
                    } catch(Exception ex1){}
                }
            }
        }catch(Exception ex){
            ex.printStackTrace();
        }
    }

    public static void main(String[] args) {
        ServidorOsoNJugadores servidor = new ServidorOsoNJugadores(12000);
        servidor.start();
    }
}
