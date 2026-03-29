/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hospital;

import org.junit.After;
import org.junit.AfterClass;
import org.junit.Before;
import org.junit.BeforeClass;
import org.junit.Test;
import static org.junit.Assert.*;

/**
 *
 * @author alumno
 */
public class HospitalTest {
    
    public HospitalTest() {
    }
    

    /**
     * Test of main method, of class Hospital.
     */
    @Test
    public void HospitalTest() {
        VistaFalsa VistaFalse = new VistaFalsa("Mikel", "Martinez", 1940, new String[]{"Tos", "Fibre", "Cansancio"});
        PresentadorAdmision PresentadorFalso = new PresentadorAdmision(VistaFalse);
        PresentadorFalso.admitirPacientes();
        PresentadorFalso.mostrarPacientesAislamiento();
        assertTrue(VistaFalse.ultimaLineaEnListado.equals("Martinez, Mikel"));
    }
}
