package oso;

import oso.clients.ClienteOso;
import oso.server.nJugadores.ServidorOsoNJugadores;
import static oso.server.nJugadores.ServidorOsoNJugadores.N_JUGADORES;


public class ServerYNClientes1NJugadores {
    public static void main(String[] args) {
        ServidorOsoNJugadores servidor = new ServidorOsoNJugadores(12000);
        servidor.start();
        
        for(int i = 0; i < N_JUGADORES; i++){
            ClienteOso cliente = new ClienteOso("localhost", 12000, i+1);
            cliente.start();
        }
    }
}
