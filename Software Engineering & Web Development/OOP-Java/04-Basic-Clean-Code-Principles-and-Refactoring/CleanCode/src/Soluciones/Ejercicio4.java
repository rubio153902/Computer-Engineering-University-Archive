package Soluciones;

public class Ejercicio4 {

    // paso 1. Modifica la firma del método para hacerlo más semantico
    // paso 2. Sustituye los ifs anidados por "case" de un "switch"
    // paso 3. Escribe los dias de la semana en un array de String de forma ordenada, usa el parametro de entrada
    // del método como indice del array para buscar el día de la semana.
        
    public static String EsUndiaDelaSemana(int dia){
        String[] diasemana = {"lunes","martes","miercoles","jueves","viernes","sabado","domingo"};
        if (dia<=0 || dia>=8){
            return "dia incorrecto";
        }
        return diasemana[dia-1];

    }

    public static void main(String[] args) {
        System.out.println(EsUndiaDelaSemana(0));
    }   
}
