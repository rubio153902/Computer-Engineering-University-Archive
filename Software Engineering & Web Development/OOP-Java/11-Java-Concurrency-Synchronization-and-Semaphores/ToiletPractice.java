/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package concurrencia;

import java.util.concurrent.Semaphore;

/**
 *
 * @author xxxvuestronombre
 */
public class ToiletPractice {
    public static void main(String[] args) {
        new ToiletPractice().init();
    }
    
    public void init(){
        /*
        Toilet MenToilet    =   new SinglePersonToilet();
        Toilet WomenToilet  =   new SinglePersonToilet();
        new Person(MenToilet, "Peter") .start();
        new Person(MenToilet,  "Josh") .start();
        new Person(WomenToilet, "Maria") .start();
        new Person(WomenToilet, "Katy")  .start();
        new Person(WomenToilet, "Emma")  .start();
        new Person(WomenToilet, "Rachel").start();
        new Person(WomenToilet, "Lucy")  .start();
        */
        Toilet DualToilet    =   new DualPersonToilet();
        new Person(DualToilet, "Peter") .start();
        new Person(DualToilet,  "Josh") .start();
        new Person(DualToilet, "Maria") .start();
        new Person(DualToilet, "Katy")  .start();
        new Person(DualToilet, "Emma")  .start();
        new Person(DualToilet, "Rachel").start();
        new Person(DualToilet, "Lucy")  .start();
    }
    
    public abstract class Toilet{
        
        abstract void use();
        
        private void logEnter(){
            System.out.println("Thread " + 
                                Thread.currentThread().getName() +
                                " enters the Toilet to pee");
        }
        
        private void logExit(){
            System.out.println("Thread " + 
                                Thread.currentThread().getName() + 
                                " leaves the Toilet");
        }
        
        private void logException(Exception ex){
             System.out.println(ex);
        }
        
        
        public void pee(){
            logEnter();
            try {
                Thread.sleep((int)(Math.random() * 500) + 250);
            } catch (InterruptedException ex) {
                logException(ex);
            }
            logExit();
        }
    }
    
    public class SinglePersonToilet extends Toilet{
        
        @Override
        public void use(){
            synchronized(this){
                pee();
            }
   
        }
    }
    public class DualPersonToilet extends Toilet{
        private Semaphore semaphore = new Semaphore(2); // Contador inicializado a 2
        @Override
        public void use(){
            try {
                semaphore.acquire();
                pee();
            } catch (InterruptedException ex) {
                System.out.println("Exception: "+ ex);
            } finally {
                semaphore.release();
            }
        }
        
    }
    
    
    public class Person extends Thread{
        private final Toilet toilet;

        public Person(Toilet toilet, String name) {
            this.toilet = toilet;
            setName(name);
        }

        @Override
        public void run() {
            while (! interrupted() ){
                try {
                    Thread.sleep((int)(Math.random() * 2000) + 1000);
                } catch (InterruptedException ex) {
                    System.out.println("Exception: " + ex);
                }
                toilet.use();
            }
        }
        
        
    }
    
}
