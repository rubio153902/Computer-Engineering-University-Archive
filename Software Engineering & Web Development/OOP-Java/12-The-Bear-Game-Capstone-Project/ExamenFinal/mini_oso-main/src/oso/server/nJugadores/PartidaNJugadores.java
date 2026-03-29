package oso.server.nJugadores;

import java.io.EOFException;
import oso.server.*;
import java.net.Socket;
import java.net.SocketException;
import java.util.logging.Level;
import java.util.logging.Logger;
import oso.common.Jugada;
import oso.common.Tablero;
import static oso.server.nJugadores.ServidorOsoNJugadores.N_JUGADORES;

public class PartidaNJugadores extends Thread{
    Tablero tablero;
    boolean esTurnoA;
    Socket[] sockets = new Socket[N_JUGADORES];
    Jugador[] jugadores = new Jugador[N_JUGADORES];
    int[] puntos = new int[N_JUGADORES];

    PartidaNJugadores(int xDim, int yDim, Socket[] sockets){
        tablero = new Tablero(xDim, yDim);
        for (int i = 0; i < N_JUGADORES; i++) {
            jugadores[i] = new Jugador(sockets[i]);
            puntos[i] = 0;
        }
    }

    @Override
    public void run() {
        try {
            for (int i = 0; i < N_JUGADORES; i++) {
                jugadores[i].open();
            }
            for (int i = 0; i < N_JUGADORES; i++) {
                jugadores[i].mandarTablero( tablero );
            }
            
            
            int quienJuega = 0;
            while( tablero.estaLleno() == false ){
                for (int i = 0; i < N_JUGADORES; i++) {
                    jugadores[i].resetObjectOutput();
                }
                
                if(quienJuega == N_JUGADORES){
                    quienJuega = 0;
                }
                Jugador jugador = jugadores[quienJuega];
                
                jugador.mandarTuTurno();
                Jugada jugada = jugador.leerJugada();
                
                if ( tablero.puedo(jugada) || jugada.OsoSos){ 
                    int osos = tablero.aplicar( jugada );
                    jugador.puntos += osos;
                }
                int[] MaxMin = Jugador.MaximoMinimoPuntos(jugadores);
                for (int i = 0; i < N_JUGADORES; i++) {
                    jugadores[i].mandarPuntos(MaxMin[0], MaxMin[1]);
                }
                
                quienJuega++;
                
                for (int i = 0; i < N_JUGADORES; i++) {
                    jugadores[i].mandarTablero( tablero );
                }
            }
                        
        } catch (EOFException | SocketException sex){
        } catch (Exception ex) {
            Logger.getLogger(PartidaNJugadores.class.getName()).log(Level.SEVERE, null, ex);
        }finally{
            for (int i = 0; i < N_JUGADORES; i++) {
                jugadores[i].close();
            }
        }
    }
    
    
    
    
}
