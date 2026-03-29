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
public class CortacespedPremium extends Cortacesped {
    
    public CortacespedPremium(Motor Motor, Cesta Cesta, Cuchilla Cuchilla) {
        super(Motor, Cesta, Cuchilla);
        
    }
    public float CalculaImporte(){
        int exceso = 0;
        if (super.ObtenerCuchilla() == 3 && super.ObtenerCapacidad()>60){
            exceso = 300;
        }
        return 3*super.CalculaImporte() + exceso;
    }
    
}
