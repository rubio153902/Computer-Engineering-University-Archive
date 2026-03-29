/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package Soluciones;

/**
 *
 * @author alumno
 */
import java.time.LocalDate;

public class Paciente {
    private String Nombre;
    private int AñoNacimiento;
    private double peso;
    private double altura;
    public Paciente(String Nombre, int AñoNacimiento, double peso, double altura){
        this.Nombre =Nombre;
        this.AñoNacimiento = AñoNacimiento;
        this.peso = peso;
        this.altura = altura;
        
    }
    private int Calculaedad(int AñoNacimiento){
        
        return LocalDate.now().getYear() - AñoNacimiento;
    }
    private double CalculaIMC(double altura, double peso){
        return (peso/Math.pow(altura,2));
    }
    public boolean RevisaRiesgoCardivascular(){
        return CalculaIMC(this.altura, this.peso)>=25.00f && Calculaedad(this.AñoNacimiento)>65;
    }
    public String getNombre(){
        return this.Nombre;
    }
    
}
