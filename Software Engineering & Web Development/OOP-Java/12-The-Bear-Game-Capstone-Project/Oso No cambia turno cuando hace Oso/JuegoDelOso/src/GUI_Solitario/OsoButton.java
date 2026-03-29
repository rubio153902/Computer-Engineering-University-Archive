/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package GUI_Solitario;

import java.awt.Dimension;
import java.awt.Font;
import javax.swing.JButton;

/**
 *
 * @author alumno
 */
public class OsoButton extends JButton{
    
    public int fila;
    public int columna; 
    public boolean heSidoUsado;
    public boolean soyOso;
    public String valor;
    
    public OsoButton(int fila, int columna) {
        setPreferredSize(new Dimension(50,50));
        setFont( new Font("Arial", Font.PLAIN, 20));
        this.fila = fila;
        this.columna = columna;
        this.valor = " ";
        this.heSidoUsado = false;
    }
    
    public String CambiaLetra(){
        if(null == valor){
            valor = " ";
        }
        else switch (valor) {
            case " ":
                valor = "O";
                break;
            case "O":
                valor = "S";
                break;
            default:
                valor = " ";
                break;
        }
        return valor;
    }
    public void setValor(String valor){
        this.valor = valor;
    }
    
}
