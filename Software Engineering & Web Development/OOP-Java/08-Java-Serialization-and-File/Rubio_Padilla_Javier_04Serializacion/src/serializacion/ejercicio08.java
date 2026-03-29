/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import com.thoughtworks.xstream.XStream;
import com.thoughtworks.xstream.io.xml.DomDriver;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.List;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 *
 * @author alumno
 */
public class ejercicio08 {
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

        XStream xstream = new XStream( new DomDriver() );
        String xml = xstream.toXML(countries);
        try {
            Files.write(Paths.get("src/data/countriesXML.xml"), xml.getBytes());
        } catch (IOException IoEx) {
            Logger.getLogger(ejercicio08.class.getName()).log(Level.SEVERE, null, IoEx);
        }
    }
    

}
