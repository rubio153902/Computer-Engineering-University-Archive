/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package greengarden65;

/**
 *
 * @author alumno
 */
public class Cesta {
    private int capacidad;
    
    public Cesta(int capacidad){
        this.capacidad = capacidad;
    }
    public int ObtenerCapacidad(){
        return this.capacidad;
    }
    public float PrecioCesta(){
        return 50 + 5 * this.capacidad;
    }
}
