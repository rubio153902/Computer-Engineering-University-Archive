/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package OsoMultijugador;

import java.io.Serializable;

/**
 *
 * @author alumno
 */
public class EstadoDevuelto implements Serializable{
    public int filaClicado;
    public int columnaClicado;
    public String valorClicado;
    public boolean hayOso;
    public int[][] BottonesConOso;
    public int numCliente;
    public boolean haAbandonado;

    public EstadoDevuelto(int numCliente, int filaClicado, int columnaClicado, String valorClicado, boolean hayOso, int[][] BottonesConOso, boolean haAbandonado) {
        this.filaClicado = filaClicado;
        this.columnaClicado = columnaClicado;
        this.valorClicado = valorClicado;
        this.hayOso = hayOso;
        this.BottonesConOso = BottonesConOso;
        this.numCliente = numCliente;
        this.haAbandonado = haAbandonado;
    }
    public EstadoDevuelto(boolean haAbandonado){
        this.haAbandonado = haAbandonado;
    }
    
}
