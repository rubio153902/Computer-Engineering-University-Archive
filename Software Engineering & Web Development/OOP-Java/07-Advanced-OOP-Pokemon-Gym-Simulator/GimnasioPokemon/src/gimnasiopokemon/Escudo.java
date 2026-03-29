/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class Escudo implements Complementos {
    private final int Diametro;
    public Escudo(int Diametro){
        this.Diametro = Diametro;
    }
    @Override
    public int valor() {
        return this.Diametro*2;
    }
    
}
