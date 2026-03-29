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
public class GreenGarden65 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        // TODO code application logic here
        Cortacesped[] cortacespedes = new Cortacesped[4];//Motor cesta cuchilla
        cortacespedes[0] = new Cortacesped(new Motor(65), new Cesta(30), new Cuchilla(2 , 17));
        cortacespedes[1] = new Cortacesped(new Motor(70), new Cesta(43), new Cuchilla(3 , 22));
        cortacespedes[2] = new CortacespedPlus(new Motor(80), new Cesta(56), new Cuchilla(2 , 15));
        cortacespedes[3] = new CortacespedPremium(new Motor(73), new Cesta(48), new Cuchilla(3, 19));
        Pedido pedido = new Pedido(cortacespedes);
        float ImportePedido = pedido.ImportePedido();
        System.out.println("El importe total del pedido es de "+ImportePedido+ " euros");

        
    }
    
}
