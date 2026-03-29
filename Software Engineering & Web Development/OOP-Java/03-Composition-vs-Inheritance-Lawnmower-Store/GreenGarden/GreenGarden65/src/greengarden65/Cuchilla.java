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
public class Cuchilla {
    private  int numCuchillas;
    private int tamano;
    public Cuchilla(int numCuchillas, int tamano){
        this.numCuchillas = numCuchillas;
        this.tamano = tamano;
    }
    public int ObtenerCuchilla(){
        return this.numCuchillas;
    }
    public float PrecioCuchilla(){
        float precio;
        if(this.numCuchillas == 2){
            precio = 10*this.tamano;
        }
        else if(this.numCuchillas == 3){
            precio = 20*this.tamano;
        }
        else{
            System.out.println("Cantidad de cuchillas introducida incorrecta.");
            precio = 0;
        }
        return precio;
    }
    
}
