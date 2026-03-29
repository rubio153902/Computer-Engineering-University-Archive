/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package GUI_Solitario;

import java.awt.Color;
import java.awt.GridLayout;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.JPanel;
import juegodeloso.Tableros;

/**
 *
 * @author alumno
 */
public class TableroSolitarioGUI implements Tableros{

    public OsoButton[][] TableroBoton;
    public OsoButton botonAntiguo = null;
    public int filas;
    public int columnas;
    public JPanel JPannelTablero;
    
    public TableroSolitarioGUI(int filas, int columnas, JPanel JPannelTablero){
        this.filas = filas;
        this.columnas = columnas;
        this.TableroBoton = new OsoButton[filas][columnas];
        this.JPannelTablero =JPannelTablero;
    }
    
    @Override
    public void inicializaTablero() {
        JPannelTablero.removeAll();
        
                
        JPannelTablero.setLayout(new GridLayout(filas,columnas));
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                OsoButton Boton = new OsoButton(i,j);
                TableroBoton[i][j] = Boton;
                
                ActionListener oyente = (ActionEvent ae) -> {
                    //OsoButton BotonActual = (OsoButton)ae.getSource();
                    if(botonAntiguo != Boton && botonAntiguo != null && !botonAntiguo.heSidoUsado){
                       botonAntiguo.setText(" ");
                       botonAntiguo.valor = " ";
                    }
                    
                    Boton.setText(Boton.CambiaLetra());
                    botonAntiguo = Boton;
                           
                };
                
                Boton.addActionListener(oyente);
                
                JPannelTablero.add(Boton);
                
                
                    
            }
        }
        JPannelTablero.revalidate();
    }
    @Override
    public boolean esPosible(int i, int j){
        return i>=0 && j>=0 && i<this.filas && j<this.columnas;
    }
    
    public void setValorBoton(int i, int j, String valor){
        TableroBoton[i][j].setValor(valor);
        TableroBoton[i][j].setText(valor);
    }
    public void pintaCasillas(int[][] MatrizCasillas, Color color){
        for (int i = 0; i < MatrizCasillas.length; i++) {
            TableroBoton[MatrizCasillas[i][0]][MatrizCasillas[i][1]].soyOso = true;
            TableroBoton[MatrizCasillas[i][0]][MatrizCasillas[i][1]].setForeground(color);
        }
        
    }
}
