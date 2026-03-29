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
public class Motor {
    private int cc;
    public Motor(int cc){
        this.cc = cc;
    }
    public float PrecioMotor(){
        return 10*this.cc;
    }
}
