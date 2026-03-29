/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p6;

import static java.lang.Thread.sleep;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 *
 * @author alumno
 */
public class ejercicio02 {
    static int N = 2;
    public static void main(String[] args) throws InterruptedException {
        PrimeCalculator[] threads = new PrimeCalculator[N];
        for(int i = 0; i < N; i++){
            threads[i] = new PrimeCalculator();
            threads[i].start();
        }

        sleep(1);
        
        for(int i = 0; i < N; i++){
            threads[i].interrupt();
        }
        
    }
}
