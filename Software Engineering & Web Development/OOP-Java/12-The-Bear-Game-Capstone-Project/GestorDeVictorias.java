/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package clasesGenerales;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.HashMap;
import java.util.Map;

/**
 *
 * @author unaip
 */
public class GestorDeVictorias {
    
    private final Map<String, Integer> registroDeVictorias;

    public GestorDeVictorias() {
        this.registroDeVictorias = new HashMap<>();
    }

    public void incrementarVictorias(String jugador, String rutaRegistro) {
        System.out.println("[GV] Cargando datos");
        cargarContadorDesdeArchivo(rutaRegistro);
        
        System.out.println("[GV] datos cargados");
        incrementarVictorias(jugador);
        
        System.out.println("[GV] Victoria incrementada");
        guardarContadorEnArchivo(rutaRegistro);
        
        System.out.println("[GV] Datos Guardados");
    }
    public void incrementarVictorias(String jugador) {
        registroDeVictorias.put(jugador, registroDeVictorias.getOrDefault(jugador, 0) + 1);
        for ( String  key : registroDeVictorias.keySet()){
            System.out.println(key+ " , " + registroDeVictorias.get(key));
        }
            
        
    }

    public void cargarContadorDesdeArchivo(String rutaRegistro) {
        try (BufferedReader br = new BufferedReader(new FileReader(rutaRegistro))) {
            String linea;
            while ((linea = br.readLine()) != null) {
                if(!linea.isBlank()&& !linea.isEmpty()){
                    System.out.printf("Linea = '%s'",linea);
                    String[] partes = linea.split(",");
                    String jugador = partes[0];
                    try{
                        int victorias = Integer.parseInt(partes[1]);
                        registroDeVictorias.put(jugador, victorias);
                    }catch(IndexOutOfBoundsException ex){}
                    
                    }
            }
            br.close();
        } catch (IOException e) {
        }
    }

    synchronized public void guardarContadorEnArchivo(String rutaRegistro) {
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(rutaRegistro))) {
            System.out.println("----Escribiendo valores.....----");
            for (Map.Entry<String, Integer> entry : registroDeVictorias.entrySet()) {
                bw.write(entry.getKey() + "," + entry.getValue());
                System.out.println(entry.getKey() + "," + entry.getValue());
                bw.newLine();
            }
            System.out.println("----Escrito correctamente en el fichero----");
            bw.close();
        } catch (IOException e) {
            // Manejar excepciones de escritura de archivo
        }
            
    }

    public void mostrarContador() {
        System.out.println("Contador de victorias:");
        for (Map.Entry<String, Integer> entry : registroDeVictorias.entrySet()) {
            System.out.println(entry.getKey() + ": " + entry.getValue());
        }
    }
}
