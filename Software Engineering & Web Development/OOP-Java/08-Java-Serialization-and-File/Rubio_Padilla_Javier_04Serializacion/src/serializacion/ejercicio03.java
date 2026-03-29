/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 *
 * @author alumno
 */
public class ejercicio03 {
    public static void main(String[] args) throws IOException {
        String filepath = "src/data/countries.csv";
        try{
            new FileReader(filepath);
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        
        List<Country> countries = Country.parseCSV(filepath);
        Map<String, Integer> mapa = new HashMap<>();
        
        for(Country country : countries){
            if(mapa.containsKey(country.getRegion())) {
                mapa.put(country.getRegion(), mapa.get(country.getRegion()) + 1);
            } else {
                mapa.put(country.getRegion(), 1);
            }
        }
        System.out.println("Region: Nº de Paises.");
        for(String region : mapa.keySet()){
            System.out.println(region + ": " + mapa.get(region));
        }

    }
}
