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
 * 
 */
public class Mafro implements Aseguradoras{
    Cliente cliente;
    Bien bien;

    public Mafro(Bien bien, Cliente cliente){
        this.bien = bien;
        this.cliente = cliente;
    } 
    @Override
    public float CalculaImporte() {
        if (bien.ObTipo().equals("vehiculo") && LocalDate.now().getYear() - cliente.ObAñoNacimiento() < 20) {
            return 0.05f * bien.ObValor(); 
        } 
        else if (bien.ObTipo().equals("vivienda") && bien.ObValor() > 200000 && cliente.ObSalario() < 20000) {
            return 0.02f * bien.ObValor(); 
        } 
        else {
            return 0.03f * bien.ObValor(); 
        }

    }

    @Override
    public int CalculaComision() {
        float importeSeguro = CalculaImporte();
        float comision;

        if (importeSeguro <= 1000) {
            comision = 0.01f * importeSeguro;
        } 
        else {
            comision = 0.03f * importeSeguro; 
        }

        return (int) Math.floor(comision); 

        
    }
    
    
}
