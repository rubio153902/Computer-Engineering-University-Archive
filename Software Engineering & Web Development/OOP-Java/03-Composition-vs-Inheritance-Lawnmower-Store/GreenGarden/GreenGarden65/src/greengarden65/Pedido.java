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
public class Pedido {
    Cortacesped[] cortacespedes;
    public Pedido(Cortacesped[] cortacespedes){
        this.cortacespedes = cortacespedes;
    }
    public float ImportePedido(){
        float ImporteTotal = 0;
        for(Cortacesped cortacesped : this.cortacespedes){
            ImporteTotal += cortacesped.CalculaImporte();
        }
        return ImporteTotal;
    }
}
