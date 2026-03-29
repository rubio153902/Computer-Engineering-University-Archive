/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class Gimnasio {
    private Pokemon[] pokemons;
    
    public Gimnasio(Pokemon[] pokemons){
        this.pokemons = pokemons;
    }
    
    public void entrenar(){
        for (Pokemon pokemon : pokemons){
            while(!pokemon.energizado()){
                pokemon.entrenar();
            }
        }
        
        for (Pokemon pokemon : pokemons){
            System.out.println(pokemon.nombre + " : " + pokemon.entrenamientos);
        }
    }
    
}
