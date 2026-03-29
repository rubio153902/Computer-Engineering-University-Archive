/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.List;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 *
 * @author alumno
 */
public class ejercicio06 {
    public static void main(String[] args) throws IOException {
        String filepath = "src/data/countries.csv";
        try{
            new FileReader(filepath);
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        List<Country> countries = Country.parseCSV(filepath);
        long media = Country.calculaMedia(countries);
        
        List<Country> countriesPorEncimaDeLaMedia = Country.MostrarSiMejor(countries, (int)media);
        

    
        try (
           FileWriter FILE_PorEncimaMedia = new FileWriter("src/data/ciudadesPorEncimaMedia.csv");      
                ){
            for (Country country : countriesPorEncimaDeLaMedia) {
                FILE_PorEncimaMedia.write(country.getCountry() + ",");
            }   
           
        } catch (IOException IoEx) {
            Logger.getLogger(ejercicio06.class.getName()).log(Level.SEVERE, null, IoEx);
        } 
        
    }
}
