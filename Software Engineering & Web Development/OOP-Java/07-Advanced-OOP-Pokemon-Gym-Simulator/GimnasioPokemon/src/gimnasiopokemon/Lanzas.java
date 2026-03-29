/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */

public class Lanzas implements Complementos {
    private final int Diametro;
    public Lanzas(int Diametro){
        this.Diametro = Diametro;
    }
    @Override
    public int valor() {
        return (int) Math.pow(this.Diametro, 2);
    }
    
}

