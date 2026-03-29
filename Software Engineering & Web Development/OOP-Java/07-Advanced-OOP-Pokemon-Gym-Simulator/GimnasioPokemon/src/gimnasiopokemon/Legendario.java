/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class Legendario extends Pokemon{
    public int chakras;
    
    public Legendario(String nombre, int energia,int chakras, Armadura armadura, Complementos[] Complementos){
        super(nombre,energia, armadura, Complementos);
        this.chakras = chakras;
    }
    public Legendario(String nombre, int energia,int chakras, Armadura armadura){
        this(nombre, energia,chakras , armadura, null);
    }
    
    @Override
    public void entrenar(){
        if (this.chakras > 1){
            this.energia = this.energia + this.armadura.Valor()*3+ 2*ValorComplementos();
            this.entrenamientos ++;
        }
        else{
            this.energia = this.energia + this.armadura.Valor()*2 + 3*ValorComplementos();
            this.entrenamientos ++;
        }
    }
    
}
