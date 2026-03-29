/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class Armadura {
    private int peso;
    private boolean esOro;
    
    public Armadura(int peso, String material){
    this.peso = peso;
    this.esOro = material.equals("oro");
    }
    
    
    
    public int Valor(){
        if(this.esOro){
            return this.peso*20;
        }
        else{
            return this.peso*10;
        }
    }
   
        
    
}






