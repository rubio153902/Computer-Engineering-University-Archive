package Soluciones;

public class Ejercicio3 {
    


        // paso 1. Modifica la firma del método para hacerlo más semantico
        // paso 2. Elimina los "else" haciendo uso de las clausulas de guardia
        // https://refactoring.guru/es/replace-nested-conditional-with-guard-clauses
        // paso 3. Codifica los mensajes como enumeraciones
    public enum mensaje{
        hora_incorrecta,
        minutos_incorrectos,
        segundos_incorrectos,
        correcto
    }
    
    public static mensaje EsUnaHoraCorrecta(int horas, int minutos, int segundos){
        
        if(horas<0 || horas>24){
            return mensaje.hora_incorrecta;
        }
        if(minutos<0 || minutos>60){
            return mensaje.minutos_incorrectos;
        }
        if(segundos<0 && segundos>60){
            return mensaje.segundos_incorrectos;
        
        }

        return mensaje.correcto;
    }

    public static void main(String[] args) {
        System.out.println(EsUnaHoraCorrecta(9,34,23));
        System.out.println(EsUnaHoraCorrecta(25,34,23));
    }
}
