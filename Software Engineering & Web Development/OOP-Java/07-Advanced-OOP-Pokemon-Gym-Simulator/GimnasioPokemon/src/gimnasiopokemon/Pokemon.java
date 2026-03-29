/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class Pokemon {
    public String nombre;
    public int energia;
    public int entrenamientos;
    public Armadura armadura;
    public Complementos[] Complementos;
    
    
    public Pokemon(String nombre, int energia, Armadura armadura, Complementos[] Complementos){
        this.nombre = nombre;
        this.energia = energia;
        this.armadura = armadura;
        this.Complementos = Complementos;
           
    }
    public Pokemon(String nombre, int energia, Armadura armadura){
        this(nombre, energia, armadura, null);
    }
    public void entrenar(){
        this.energia = this.energia + this.armadura.Valor() + ValorComplementos();
        this.entrenamientos ++;
    }
    
    public boolean energizado(){
        return (this.energia >= 1000);
    }
    protected int ValorComplementos(){
        int valorTotal = 0;
        if(TieneComplementos()){
            for(Complementos complemento : Complementos){
                valorTotal += complemento.valor();
            }
        }
        return valorTotal;
    }
    public boolean TieneComplementos(){
        return this.Complementos != null;
    }
}
