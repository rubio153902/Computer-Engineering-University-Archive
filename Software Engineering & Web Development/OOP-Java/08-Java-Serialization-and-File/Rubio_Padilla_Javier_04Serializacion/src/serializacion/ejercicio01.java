/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package serializacion;


import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.util.List;

/**
 * /home/alumno/Descargas/Serializacion/src/data/cities.csv
 * @author alumno
 */
public class ejercicio01 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws IOException {
        String filepath = "src/data/countries.csv";
        try{
            new FileReader(filepath);
        }catch(FileNotFoundException fileException){
            System.out.println("NO SE ENCUENTRA EL FICHERO");
        }
        List<Country> countries = Country.parseCSV(filepath);
        System.out.println("Lista de países:");
        countries.forEach( System.out::println );
        System.out.println("Hay un total de " + countries.size() + " paises.");


    }
}
    

