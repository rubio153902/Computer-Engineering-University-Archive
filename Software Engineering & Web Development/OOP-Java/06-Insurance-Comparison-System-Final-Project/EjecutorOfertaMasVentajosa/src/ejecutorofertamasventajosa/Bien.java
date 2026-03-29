/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package ejecutorofertamasventajosa;

/**
 *
 * @author alumno
 */
public class Bien {
    private final String Tipo;
    private final float Valor;
    public Bien(String Tipo, float Valor){
        this.Valor = Valor;
        this.Tipo = Tipo;
    }
    public float ObValor(){
        return this.Valor;
    }
    public String ObTipo(){
        return this.Tipo;
    }
    public boolean EsUnBienCorrecto(){
        return (this.Tipo.equals("vivienda") && this.Valor >= 50000) || (this.Tipo.equals("vehiculo") && this.Valor <= 50000 && this.Valor >= 0);
    }
    
}
