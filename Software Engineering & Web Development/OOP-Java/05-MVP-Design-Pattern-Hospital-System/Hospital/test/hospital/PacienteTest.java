/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hospital;

import org.junit.Test;
import static org.junit.Assert.*;

/**
 *
 * @author alumno
 */
public class PacienteTest {
    
    public PacienteTest() {
        
    }

    @Test
    public void testRequiereAislamiento() {
    }
    @Test
    public void Un_paciente_mayor_con_dos_sintomas_covid_requiere_aislamiento()
    {
        // Dado un paciente de más de 70 años que tiene dos sintomas COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{"Tos", "Cansancio"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver cierto
        assertTrue(requiereAislamiento);
    }
    @Test
    public void Un_paciente_mayor_con_un_sintoma_covid_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{"Tos", "Diarrea", "Nauseas"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    
    @Test
    public void Un_paciente_mayor_con_dos_sintoma_covid_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{"Fiebre", "Cansancio", "Diarrea"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertTrue(requiereAislamiento);
    }
    @Test
    public void Un_paciente_mayor_con_dos_sintomas_y_un_sintoma_covid_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{"Cansancio", "Diarrea"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    @Test
    public void Un_paciente_joven_con_dos_sintoma_covid_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 2001;
        paciente.sintomas = new String[]{ "Tos", "Cansancio"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    @Test
    public void Un_paciente_mayor_con_tres_sintomas_y_tres_sintoma_covid_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{ "Tos", "Cansancio", "Fiebre"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertTrue(requiereAislamiento);
    }
    @Test
    public void JesuCristo_con_tres_sintomas_y_tres_sintoma_covid_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 0;
        paciente.sintomas = new String[]{ "Tos", "Cansancio", "Fiebre"};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    @Test
    public void Un_paciente_mayor_sin_sintomas_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 1940;
        paciente.sintomas = new String[]{};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    @Test
    public void JesuCristo_mayor_sin_sintomas_no_requiere_aislamient()
    {
        // Dado un paciente de más de 70 años que tiene un sintoma COVID19
        Paciente paciente = new Paciente();
        paciente.annoNacimiento = 0;
        paciente.sintomas = new String[]{};
        // Cuando chequeo si requiere o no aislamiento
        Boolean requiereAislamiento = paciente.requiereAislamiento();
        // Entonces debe devolver falso
        assertFalse(requiereAislamiento);
    }
    
    @Test
    public void Paciente_con_nombre_y_apellido(){
        Paciente paciente = new Paciente();
        paciente.nombre = "Mikel";
        paciente.apellido1 = "Martinez";
        assertTrue(paciente.ApellidocomaNombre().equals("Martinez, Mikel"));
    }
    
    @Test
    public void Paciente_con_apellidos(){
        Paciente paciente = new Paciente();
        paciente.nombre = "";
        paciente.apellido1 = "Martinez";
        assertTrue(paciente.ApellidocomaNombre().equals("Martinez")); 
    }
    
    @Test
    public void Paciente_con_nombre(){
        Paciente paciente = new Paciente();
        paciente.nombre = "Mikel";
        paciente.apellido1 = "";
        assertTrue(paciente.ApellidocomaNombre().equals("Mikel")); 
    }
    
    @Test
    public void Paciente_con_nada(){
        Paciente paciente = new Paciente();
        paciente.nombre = "";
        paciente.apellido1 = "";
        assertTrue(paciente.ApellidocomaNombre().equals("-")); 
    }    
}
