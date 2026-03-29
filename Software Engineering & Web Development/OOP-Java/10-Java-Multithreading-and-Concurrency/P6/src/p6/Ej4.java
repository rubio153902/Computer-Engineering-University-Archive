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
public class Ej4 {
    private ArrayList<Long> listLong;
    public static void main(String[] args) throws InterruptedException {
        Ej4 obj = new Ej4();
        obj.init();
    }
        
    
    
    public void init() throws InterruptedException{
      listLong = new ArrayList<>();  
      PrimeNumberCalculator thread1 = new PrimeNumberCalculator(listLong);
      PrimeNumberCalculator thread2 = new PrimeNumberCalculator(listLong);
      thread1.start();
      thread2.start();
      thread1.join();
      thread2.join();
      for(long prime : listLong) {
          System.out.println(prime);
        }
      
    }
}
