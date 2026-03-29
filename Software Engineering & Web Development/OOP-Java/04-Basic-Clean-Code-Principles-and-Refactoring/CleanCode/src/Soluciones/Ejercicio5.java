package Soluciones;

public class Ejercicio5 {
    
        // paso 1. Modifica la firma del método para hacerlo más semantico
        // paso 2. Ordena todas los condicionales que devuelven lo mismo en la misma sentencia IF
        // paso 3. Elimina los "else" haciendo uso de las clausulas de guardia
    public static String DiasDelMes(int mes){

        if(mes == 2){
            return "es un mes de 28 o 29 días";
        }
        if (mes == 1 || mes == 3 || mes == 5 || mes == 7 || mes == 8 || mes == 10 || mes == 12 ){
            return "es un mes 31 días";
        }
        if(mes == 4 || mes == 6 || mes == 9 || mes == 11){
            return "es un mes 30 días";
        }
        return "es un mes incorrecto";
        
    }

    public static void main(String[] args) {
        System.out.println(DiasDelMes(11));
    }
    
    
}
