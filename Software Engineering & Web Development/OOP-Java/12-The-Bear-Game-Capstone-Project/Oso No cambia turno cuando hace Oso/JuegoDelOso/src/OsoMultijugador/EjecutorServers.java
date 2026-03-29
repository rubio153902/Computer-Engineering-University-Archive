/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package OsoMultijugador;

import ChatEnRed.ServidorChatEnRed;
import MultiPartidaPackage.MultiPartidaServerOso;
import static java.lang.Thread.sleep;

/**
 *
 * @author alumno
 */
public class EjecutorServers {
    public static void main(String[] args) throws InterruptedException {
        
        ServidorChatEnRed serverChat = new ServidorChatEnRed(12000);
        serverChat.start();
        MultiOsoServer serverOso = new MultiOsoServer(12001);
        serverOso.start();
        
        /*serverOso.join();
        while(!serverChat.isInterrupted()){//intento de que el server chat cierre tambien
            serverChat.interrupt();
            sleep(1);
        }*/
        
    }
}
/*

        while(true){
            MultiOsoServer serverOso = new MultiOsoServer(12001);
            serverOso.start();
            serverOso.join();
        }

*/
