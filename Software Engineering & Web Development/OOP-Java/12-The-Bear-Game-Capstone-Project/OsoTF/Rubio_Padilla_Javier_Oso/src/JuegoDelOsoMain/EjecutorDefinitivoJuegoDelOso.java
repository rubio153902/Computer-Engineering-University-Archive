/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package JuegoDelOsoMain;

import BotPackage.Bot;
import ChatEnRed.ServidorChatEnRed;
import MultiPartidaPackage.MultiPartidaServerOso;
import static java.lang.Thread.sleep;
import java.util.logging.Level;
import java.util.logging.Logger;
import multijugadorConConfiguracion.ClienteConConfiguracion;

/**
 *
 * @author alumno
 */
public class EjecutorDefinitivoJuegoDelOso {
    public static void main(String[] args) {
        VistaMain vista = new VistaMain();
        ServidorChatEnRed serverChat = new ServidorChatEnRed(12000);
        serverChat.start();
        MultiPartidaServerOso serverOso = new MultiPartidaServerOso(12001);
        serverOso.start();
        try {
            sleep((long) 1000.00);
        } catch (InterruptedException ex) {
            Logger.getLogger(EjecutorDefinitivoJuegoDelOso.class.getName()).log(Level.SEVERE, null, ex);
        }
        while(true){
            int pide = vista.pedirTipoDeJugadorAIniciar();
            if(pide == 0){
                new Bot();
            }
            else{
                new ClienteConConfiguracion().setVisible(true);
            }
            
            
        }
    }
}
