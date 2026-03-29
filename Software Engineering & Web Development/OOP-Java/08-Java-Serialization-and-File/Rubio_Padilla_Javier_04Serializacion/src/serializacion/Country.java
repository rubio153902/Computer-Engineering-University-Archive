/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import java.io.BufferedReader;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.io.Serializable;
import java.util.logging.Level;
import java.util.logging.Logger;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

/**
 * Country,Region,Population,Area,y GDP
 * @author alumno
 */
public class Country implements Serializable{
    private final String Country;
    private final String Region;
    private final int Population;
    private final Double Area;
    private final Double GDP;
    public List<City> cities = new ArrayList<>();
    
    public Country(String Country, String Region, int Population, Double Area, Double GDP){
        this.Country = Country;
        this.Region = Region;
        this.Population = Population;
        this.Area = Area;
        this.GDP = GDP;
        
    }
    
    //Double.parseDouble( parts[1] )
    //public static void main(String[] args) {
    public static List<Country> parseCSV(String filepath) throws FileNotFoundException, IOException{
        List<Country> countries = new ArrayList<>();
            
        try (BufferedReader br = new BufferedReader(new FileReader(filepath))) {

                    
            for (String line; (line = br.readLine()) != null;) {
                String[] parts = line.split(",");
                if(parts.length == 20){
                    try{ Country country = new Country(
                        parts[0],
                        parts[1],
                        Integer.parseInt(parts[2] ),
                        Double.valueOf( parts[3] ),
                        Double.valueOf( parts[8] ));
                    countries.add(country);
                    } catch (ArrayIndexOutOfBoundsException | NumberFormatException aibe){

                    }
                }

                
                
            }
        } catch (IOException ex) {
            Logger.getLogger(Country.class.getName()).log(Level.SEVERE, null, ex);
        } 
        
        
        return countries;
    }
    public static void writeCSV(List<Country> countries){
        
    }
    
    public int getPopulation(){
        return this.Population;
    }

    public String getCountry() {
        return this.Country;
    }

    public String getRegion() {
        return this.Region;
    }

    public List<City> getCities() {
        return cities;
    }
    
    public static long calculaMedia(List<Country> countries){
        long media = 0;
        for(Country country : countries){
            media += country.getPopulation();
        }

        return media/countries.size();
    }
    public static List<Country> MostrarSiMejor(List<Country> countries, int EsMejor){
        List<Country> countriesPorEncima = new ArrayList<>();
        for(Country country : countries){
            if(country.getPopulation()>EsMejor){
                countriesPorEncima.add(country);
            }
        }
        return countriesPorEncima;
    }
    
    public void addcities(City city){
        this.cities.add(city);
    }
    public static String CountryMaxDifBetweenCities(List<Country> countries){
        Country CountryMaxDif = null;
        int MaxDif = 0;
        int Dif;
        for(Country country : countries){
            if(country.getCities() != null && country.getCities().size() >= 2){
                
                List<City> cities = country.getCities();
                Collections.sort(cities, Comparator.comparingInt(City::getPopulation));
                Dif = cities.get(country.getCities().size()-1).getPopulation() - cities.get(0).getPopulation();
                if(Dif>MaxDif){
                    CountryMaxDif = country;
                    MaxDif = Dif;
                }
            }
        }
        if(CountryMaxDif == null){
            return "ERROR COUNTRY DIFERENCIA NULA";
        }
        return "El pais con la diferencia de habitantes mas grande es: " + CountryMaxDif.getCountry();
    }

    public static boolean CiudadesIguales(List<City> ciudades, List<City> ciudadesStream){
        if(ciudades.size() != ciudadesStream.size()){
            return false;
        }
        for(int i = 0 ; i < ciudades.size() ; i++){
            City city = ciudades.get(i);
            City CityStream = ciudadesStream.get(i);
            if(!city.equals(CityStream)){
                return false;
            }
        }
        
        return true;
    }
    @Override
    public String toString() {
        return "Country{" + "name = " + this.Country + ", Region = " + this.Region + " Population = " + this.Population + " Area = " + this.Area + " GDP = " + this.GDP + "}";
    }
    
}
