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
public class PrimeCalculator extends Thread{
    
    private ArrayList<Long> listLong;
    
    public PrimeCalculator(ArrayList<Long> listLong) {
        this.listLong = listLong;
    }

    public PrimeCalculator() {
    }

    
    @Override
    public void run(){
       while(!interrupted()){
           long numero = (long) (Math.random() * 299792458);
           if (isPrime(numero)){
               this.listLong.add(numero);
           }
        } 
    }
    
    public static boolean isPrime(final long n){
        if ( n < 2 || n % 2 == 0) return false;
        for (int i = 3, ii = 9; ii <= n; i+=2, ii+=(i+1)*4)
            if (n % i == 0) return false;
        return true;
    }
    
}
