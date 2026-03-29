/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package Historico;

import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 *
 * @author alumno
 */
public class historico {
    Map<String, Integer> mapa = new HashMap<>();
    public static String filepath = "src/Historico/historico.csv";
    
    public static List<Usuario> leerHistorico() throws IOException {
        try{
            new FileReader(filepath);
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        List<Usuario> usuarios = Usuario.parseCSV(filepath);
        return usuarios;
    }
    
    
    public static void escribirHistorico(List<Usuario> usuarios){
        try (
           FileWriter escribeHistorico = new FileWriter(filepath);      
                ){
            escribeHistorico.write("usuario" + "," + "victorias" + "\n");
            for (Usuario usuario : usuarios) {
                escribeHistorico.write(usuario.nombre + "," + usuario.victorias + "\n");
            }   
           
        } catch (IOException IoEx) {
            Logger.getLogger(historico.class.getName()).log(Level.SEVERE, null, IoEx);
        }
    }
}
