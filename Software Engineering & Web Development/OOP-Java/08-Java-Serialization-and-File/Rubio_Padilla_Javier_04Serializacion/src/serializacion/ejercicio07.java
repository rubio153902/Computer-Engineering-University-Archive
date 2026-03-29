/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package serializacion;

import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.util.List;


/**
 *
 * @author alumno
 */
public class ejercicio07 {

    /**
     * @param args the command line arguments
     * @throws java.io.IOException
     */
    public static void main(String[] args) throws IOException, ClassNotFoundException {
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
        
        ObjectOutputStream salida=
                new ObjectOutputStream(
                        new FileOutputStream("src/data/countriesAndcities.bin"));
      
        salida.writeObject( countries );
      
        salida.close();
        
        ObjectInputStream entrada=new ObjectInputStream(
                new FileInputStream("src/data/countriesAndcities.bin"));
        
        List<Country> countriesDeStream =
                (List<Country>) entrada.readObject();
        int contadorDePaisesIguales = 0;
        for (int i = 0; i< countries.size() ; i++){
            Country country = countries.get(i);
            Country countryStream = countriesDeStream.get(i);
            if(Country.CiudadesIguales(country.getCities(), countryStream.getCities())){
                contadorDePaisesIguales += 1;
            }
        }
        

        System.out.println("Hay " + contadorDePaisesIguales + " paises con las referencias iguales.");
        if(contadorDePaisesIguales == countries.size() && contadorDePaisesIguales == countriesDeStream.size()){
            System.out.println("Por lo que todos los paises tienen las referencias correctas.");
        }
        else{
            System.out.println("Por lo que no todos los paises tienen las referencias correctas");
        }
        
    }
        
}
    

