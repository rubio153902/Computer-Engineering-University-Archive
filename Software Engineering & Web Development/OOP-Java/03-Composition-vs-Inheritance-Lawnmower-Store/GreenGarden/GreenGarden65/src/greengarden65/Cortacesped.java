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
public class Cortacesped {
    private Motor Motor;
    private Cesta Cesta;
    private Cuchilla Cuchilla;
    public Cortacesped(Motor Motor, Cesta Cesta, Cuchilla Cuchilla){
        this.Cesta = Cesta;
        this.Cuchilla = Cuchilla;
        this.Motor = Motor;
    }
    public int ObtenerCuchilla(){
        return Cuchilla.ObtenerCuchilla();
    }
    public int ObtenerCapacidad(){
        return Cesta.ObtenerCapacidad();
    }
    public float CalculaImporte(){
        return 50 + Motor.PrecioMotor() + Cesta.PrecioCesta() + Cuchilla.PrecioCuchilla();
    }
    
}
