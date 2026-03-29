package Soluciones;

public class Ejercicio6 {
    
    public static void main(String[] args) {
        // paso 1. Crea una clase "Dni". Añade un método público para validar la letra de control.
        // paso 2. Sustituye el switch por un array de chars
        // paso 3. Sustituye el array de char por un string. Pedes hacer uso de charAt para seleccionar un determinado caracter del string
        Dni Dni = new Dni();
        System.out.println(Dni.LetraDNI(73449113));
        System.out.println(Dni.LetraDNI(73519814));
    }
    
}
