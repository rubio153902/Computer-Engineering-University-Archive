/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package Historico;

import java.io.BufferedReader;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.io.Serializable;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 *
 * @author alumno
 */
public class Usuario implements Serializable{
    public String nombre;
    public Integer victorias;

    public Usuario(String nombre, Integer victorias) {
        this.nombre = nombre;
        this.victorias = victorias;
    }
    public static List<Usuario> parseCSV(String filepath) throws FileNotFoundException, IOException{
        List<Usuario> usuarios = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(filepath))) {

                    
            for (String line; (line = br.readLine()) != null;) {
                String[] parts = line.split(",");
                if(parts.length == 2){
                    try{ Usuario usuario = new Usuario(
                        parts[0],
                        Integer.valueOf(parts[1]));
                    usuarios.add(usuario);
                    } catch (ArrayIndexOutOfBoundsException | NumberFormatException aibe){

                    }
                }

                
                
            }
        } catch (IOException ex) {
            Logger.getLogger(Usuario.class.getName()).log(Level.SEVERE, null, ex);
        } 
        return usuarios;
    }
    public static Map<String, Integer> mapaLista(List<Usuario> usuarios){
        Map<String, Integer> mapa = new HashMap<>();
        for(Usuario usuario : usuarios){
            mapa.put(usuario.nombre, usuario.victorias);
        }
        
        return mapa;
        
    }
    public static void imprimeLista(List<Usuario> usuarios){
        for(Usuario usuario : usuarios){
            System.out.println(usuario.nombre + "," + usuario.victorias);
        }
        
    }
}
 