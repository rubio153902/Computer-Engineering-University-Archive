/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p6;

import java.util.ArrayList;

/**
 *
 * @author alumno
 */
public class PrimeAverager extends Thread{
    public void SOUTaverage(ArrayList<Long> listLong){
        long sum;
        sum = 0;
        for(long prime : listLong) {
         sum += prime;
        }
        
        System.out.println(sum / listLong.size());
    }
}
