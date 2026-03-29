/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package serializacion;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.io.Serializable;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Objects;

/**
 *
 * @author alumno
 */
public class City implements Serializable {

    private String city;
    private String country;
    private int population;
    private Country countryRef;

    public City(String city, String country, int population, List<Country> countries) {
        this.city = city;
        this.country = country;
        this.population = population;
    }
    public static List<City> parseCSV(String path, List<Country> countries) throws IOException {
        List<City> cities = new ArrayList<>();
        
        
        Map<String, Country> countriesByName = new HashMap<>();
        for(Country country : countries){
            countriesByName.put(country.getCountry().trim(),country);
        }
        
        BufferedReader br = new BufferedReader(new FileReader(path));
        
        
        for (String line; (line = br.readLine()) != null;) {
            String[] parts = line.split(",");
            if(parts.length == 11){
                try{ City city = new City(
                    parts[1],
                    parts[4],
                    Integer.parseInt(parts[9]), 
                    countries);
                cities.add(city);
                
                
                
                Country countryRef = countriesByName.get(city.getCountry());
                
                if(countryRef != null){
                    city.setCountryRef(countryRef);
                    countryRef.addcities(city);
                }
                } catch (ArrayIndexOutOfBoundsException | NumberFormatException aibe){

                }
            }
        }
        
        return cities;
    }
    public static List<City> MayorHabitantes(List<City> cities, int n){
        List<City> CiudadesMasHab = new ArrayList<>();
        Collections.sort(cities, Comparator.comparingInt(City::getPopulation).reversed());
        CiudadesMasHab.addAll(cities.subList(0, n));
        return CiudadesMasHab;
    }

    public String getCity() {
        return city;
    }

    public String getCountry() {
        return country;
    }

    public int getPopulation() {
        return population;
    }

    public Country getCountryRef() {
        return countryRef;
    }

    public void setCountryRef(Country countryRef) {
        this.countryRef = countryRef;
    }

    @Override
    public int hashCode() {
        int hash = 3;
        return hash;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }
        if (obj == null) {
            return false;
        }
        if (getClass() != obj.getClass()) {
            return false;
        }
        final City other = (City) obj;
        if (this.population != other.population) {
            return false;
        }
       
        
        return  Objects.equals(this.city, other.city);
    }

    
    @Override
    public String toString() {
        return "City{" + "city=" + city + ", country=" + country + ", population=" + population + ", countryRef=" + countryRef + '}';
    }

}
