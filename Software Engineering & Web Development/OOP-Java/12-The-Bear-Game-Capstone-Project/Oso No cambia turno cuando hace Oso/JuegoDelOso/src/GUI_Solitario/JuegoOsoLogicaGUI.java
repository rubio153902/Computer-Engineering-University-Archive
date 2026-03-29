/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package GUI_Solitario;

import java.awt.Color;
import javax.swing.JLabel;

/**
 *
 * @author alumno
 */
public class JuegoOsoLogicaGUI {
    TableroSolitarioGUI tablero;
    public int osos;
    public JLabel etiquetaOsos;

    public JuegoOsoLogicaGUI(TableroSolitarioGUI tablero, JLabel etiquetaOsos) {
        this.tablero = tablero;
        this.osos = 0;
        this.etiquetaOsos = etiquetaOsos;
    }
    public JuegoOsoLogicaGUI(TableroSolitarioGUI tablero) {
        this.tablero = tablero;
        this.osos = 0;
    }
    
    public void habilitarTablero(){
        for(int i = 0; i < tablero.filas; i++){
           for(int j = 0; j < tablero.columnas; j++){
               tablero.TableroBoton[i][j].setEnabled(true);
           } 
        }
    }
    
    public void deshabilitarTablero(){
        for(int i = 0; i < tablero.filas; i++){
           for(int j = 0; j < tablero.columnas; j++){
               tablero.TableroBoton[i][j].setEnabled(false);
           } 
        }
    }
    
    public void compruebaOso(){
        for (int i = 0; i < this.tablero.filas; i++) {
            for (int j = 0; j < this.tablero.columnas; j++) {
                
                if("S".equals(this.tablero.TableroBoton[i][j].valor)){
                    if(this.tablero.esPosible(i+1, j) && this.tablero.esPosible(i-1, j)){//Comprobar en vertical
                        if("O".equals(this.tablero.TableroBoton[i+1][j].valor) && "O".equals(this.tablero.TableroBoton[i-1][j].valor)
                                && !this.tablero.TableroBoton[i+1][j].soyOso && !this.tablero.TableroBoton[i-1][j].soyOso && !this.tablero.TableroBoton[i][j].soyOso){
                            this.tablero.TableroBoton[i-1][j].soyOso = true;
                            this.tablero.TableroBoton[i][j].soyOso = true;
                            this.tablero.TableroBoton[i+1][j].soyOso = true;
                            this.osos += 1;
                            this.etiquetaOsos.setText(String.valueOf(this.osos));
                            this.tablero.TableroBoton[i-1][j].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i][j].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i+1][j].setForeground(Color.MAGENTA);
                        }
                    }
                    
                    if(this.tablero.esPosible(i, j+1) && this.tablero.esPosible(i, j-1)){//Comprobar en horizontal
                        if("O".equals(this.tablero.TableroBoton[i][j+1].valor) && "O".equals(this.tablero.TableroBoton[i][j-1].valor)
                                && !this.tablero.TableroBoton[i][j+1].soyOso && !this.tablero.TableroBoton[i][j-1].soyOso && !this.tablero.TableroBoton[i][j].soyOso){
                            this.tablero.TableroBoton[i][j-1].soyOso = true;
                            this.tablero.TableroBoton[i][j].soyOso = true;
                            this.tablero.TableroBoton[i][j+1].soyOso = true;
                            this.osos += 1;
                            this.etiquetaOsos.setText(String.valueOf(this.osos));
                            this.tablero.TableroBoton[i][j-1].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i][j].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i][j+1].setForeground(Color.MAGENTA);
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i+1, j+1) && this.tablero.esPosible(i-1, j-1)){//Comprobar en diagonal
                        if("O".equals(this.tablero.TableroBoton[i+1][j+1].valor) && "O".equals(this.tablero.TableroBoton[i-1][j-1].valor)
                                && !this.tablero.TableroBoton[i+1][j+1].soyOso && !this.tablero.TableroBoton[i-1][j-1].soyOso && !this.tablero.TableroBoton[i][j].soyOso){
                            this.tablero.TableroBoton[i-1][j-1].soyOso = true;
                            this.tablero.TableroBoton[i][j].soyOso = true;
                            this.tablero.TableroBoton[i+1][j+1].soyOso = true;
                            this.osos += 1;
                            this.etiquetaOsos.setText(String.valueOf(this.osos));
                            this.tablero.TableroBoton[i-1][j-1].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i][j].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i+1][j+1].setForeground(Color.MAGENTA);
                        }
                    }
                    
                    
                    if(this.tablero.esPosible(i-1, j+1) && this.tablero.esPosible(i+1, j-1)){//Comprobar en diagonal inversa
                        if("O".equals(this.tablero.TableroBoton[i-1][j+1].valor) && "O".equals(this.tablero.TableroBoton[i+1][j-1].valor)
                                && !this.tablero.TableroBoton[i-1][j+1].soyOso && !this.tablero.TableroBoton[i+1][j-1].soyOso && !this.tablero.TableroBoton[i][j].soyOso){
                            this.tablero.TableroBoton[i+1][j-1].soyOso = true;
                            this.tablero.TableroBoton[i][j].soyOso = true;
                            this.tablero.TableroBoton[i-1][j+1].soyOso = true;
                            this.osos += 1;
                            this.etiquetaOsos.setText(String.valueOf(this.osos));
                            this.tablero.TableroBoton[i+1][j-1].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i][j].setForeground(Color.MAGENTA);
                            this.tablero.TableroBoton[i-1][j+1].setForeground(Color.MAGENTA);
                            
                        }
                    }
                }
                
                
            }
        }
    }
    
    public boolean esFinal() {
        for (int i = 0; i < this.tablero.filas; i++) {
            for (int j = 0; j < this.tablero.columnas; j++) {
                if(" ".equals(this.tablero.TableroBoton[i][j].valor)){
                    return false;
                }
            }
        }
        return true;
    }
    
}
