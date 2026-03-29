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
public class CortacespedPlus extends Cortacesped {
    
    public CortacespedPlus(Motor Motor, Cesta Cesta, Cuchilla Cuchilla) {
        super(Motor, Cesta, Cuchilla);
        
    }
    public float CalculaImporte(){
        int exceso = 0;
        if (super.ObtenerCuchilla() == 3){
            exceso = 200;
        }
        return 2*super.CalculaImporte() + exceso;
    }
    
}
