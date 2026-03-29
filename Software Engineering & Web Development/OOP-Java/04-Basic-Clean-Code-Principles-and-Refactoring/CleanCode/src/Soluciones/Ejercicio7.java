package Soluciones;

        // Crea una clase "Paciente" que encapsule en atributos el nombre, el año de nacimiento, el peso y la altura.
        // Añade métodos privados para calcular la edad y el IMC
        // Añade un método publico para saber si tiene riesgo cardiovascular o no.
        // Modifica el método estatico para recibir un array de Pacientes. Mejora el nombre del método.

public class Ejercicio7 {
    public static void PacientesBajoRiesgo(Paciente[] Pacientes){
        for(Paciente paciente : Pacientes){
            if (paciente.RevisaRiesgoCardivascular()){
                System.out.println( paciente.getNombre() + " tiene riesgo cardiovascular");
            }
        }

    }

    public static void main(String[] args) {  

         Paciente[] Pacientes = new Paciente[3];
         Pacientes[0] = new Paciente("paciente1", 2001, 80.2, 1.84);
         Pacientes[1] = new Paciente("paciente2", 1940, 90.2, 1.75);
         Pacientes[2] = new Paciente("paciente3", 2001, 89.2, 1.75);
         PacientesBajoRiesgo(Pacientes);
    }


    
}
