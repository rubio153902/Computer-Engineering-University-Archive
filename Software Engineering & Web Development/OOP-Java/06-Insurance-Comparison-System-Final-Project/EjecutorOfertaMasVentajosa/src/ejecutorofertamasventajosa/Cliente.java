/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package ejecutorofertamasventajosa;

import java.time.LocalDate;

/**
 *
 * @author alumno
 */
public class Cliente {
    private int AñoNacimiento;
    private float Salario;
    public Cliente(int AñoNacimiento, float Salario){
        this.AñoNacimiento = AñoNacimiento;
        this.Salario = Salario;
    }
    public int ObAñoNacimiento(){
        return this.AñoNacimiento;
    }
    public float ObSalario(){
        return this.Salario;
    }
    public boolean EsUnClienteCorrecto(){
        return (this.AñoNacimiento > 1900 && LocalDate.now().getYear() > this.AñoNacimiento);
    }
}
