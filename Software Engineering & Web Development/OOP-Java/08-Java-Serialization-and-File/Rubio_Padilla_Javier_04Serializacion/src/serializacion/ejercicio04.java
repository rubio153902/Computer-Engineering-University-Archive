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
public class ejercicio04 {
    
    public static void main(String[] args) throws IOException {
        String filepathcities = "src/data/cities.csv";
        String filepath = "src/data/countries.csv";
        
        try{
            
            new FileReader(filepathcities);
            new FileReader(filepath);
            
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        
        
        
        List<Country> countries = Country.parseCSV(filepath);
        
        List<City> cities = City.parseCSV(filepathcities, countries);
        
        
        for(Country country : countries){
            System.out.println(country.getCountry() + " tiene " + country.getCities().size() +" ciudades." );
        }
        System.out.println("Hay un total de " + cities.size() + " ciudades.");

    }
        

}
