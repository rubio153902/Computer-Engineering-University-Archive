/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p6;

import static java.lang.Thread.interrupted;
import java.util.ArrayList;

/**
 *
 * @author alumno
 */
public class PrimeNumberCalculator extends Thread{
    
    private ArrayList<Long> listLong;
    
    public PrimeNumberCalculator(ArrayList<Long> listLong) {
        this.listLong = listLong;
    }

    
    @Override
    public void run(){
       while(!interrupted()){
           long numero = (long) (Math.random() * 299792458);
           if (isPrime(numero) && (100000000 <= numero) && (numero <= 2 * 100000000)){
               this.listLong.add(numero);
               //interrupt(); 
               return;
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
