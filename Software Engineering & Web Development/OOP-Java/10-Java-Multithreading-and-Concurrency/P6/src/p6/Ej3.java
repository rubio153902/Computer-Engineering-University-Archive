/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p6;

import static java.lang.Thread.sleep;
import java.util.ArrayList;

/**
 *
 * @author alumno
 */
public class Ej3 {
    private ArrayList<Long> listLong;
    public static void main(String[] args) throws InterruptedException {
        Ej3 obj = new Ej3();
        obj.init();
    }
    public void init() throws InterruptedException{
        listLong = new ArrayList<>();
        PrimeCalculator[] threads = new PrimeCalculator[Runtime.getRuntime().availableProcessors()-1];

        for (int i = 0 ; i < Runtime.getRuntime().availableProcessors()-1 ; i++) {
            threads[i] = new PrimeCalculator(listLong);
            threads[i].start();
        }
        
        PrimeAverager threadAverager = new PrimeAverager();
        while(true){
            sleep(1000);
            threadAverager.SOUTaverage(listLong);
        }
        
    }
}
