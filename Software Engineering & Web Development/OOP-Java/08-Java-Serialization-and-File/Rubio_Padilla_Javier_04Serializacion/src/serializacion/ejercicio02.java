/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.util.List;

/**
 *
 * @author alumno
 */
public class ejercicio02 {
    public static void main(String[] args) throws IOException {
        String filepath = "src/data/countries.csv";
        try{
            new FileReader(filepath);
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        List<Country> countries = Country.parseCSV(filepath);
        long media = Country.calculaMedia(countries);
        
        List<Country> CountriesPorEncimaLaMedia = Country.MostrarSiMejor(countries, (int)media);
        System.out.println("Lista de países:");
        CountriesPorEncimaLaMedia.forEach( System.out::println );
        System.out.println("Hay un total de " + CountriesPorEncimaLaMedia.size() + " paises por encima de la media.");
        

    }
        
}

