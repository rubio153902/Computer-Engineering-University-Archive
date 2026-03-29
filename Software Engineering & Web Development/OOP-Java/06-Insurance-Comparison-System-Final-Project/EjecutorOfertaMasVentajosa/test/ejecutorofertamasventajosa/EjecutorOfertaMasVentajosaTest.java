/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package ejecutorofertamasventajosa;

import org.junit.Test;
import static org.junit.Assert.*;

/**
 *
 * @author alumno
 */
public class EjecutorOfertaMasVentajosaTest {
    
    public EjecutorOfertaMasVentajosaTest() {
    }

    @Test
    public void testMain() {
    }
    @Test
    public void Cliente_Con_Datos_Correctos() {
        assertTrue(new Cliente(1970,20000).EsUnClienteCorrecto());
    }
    @Test
    public void Cliente_Con_Datos_Inorrectos_Año_menor_1900() {
        assertFalse(new Cliente(1899,20000).EsUnClienteCorrecto());
    }
    @Test
    public void Cliente_Con_Datos_Inorrectos_Año_mayor_Actual() {
        assertFalse(new Cliente(2900,20000).EsUnClienteCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Correctos_vivienda() {
        assertTrue(new Bien("vivienda",50000).EsUnBienCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Correctos_vehiculo() {
        assertTrue(new Bien("vehiculo",20000).EsUnBienCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Inorrectos_vivienda_valor_menor_50000() {
        assertFalse(new Bien("vivienda",20000).EsUnBienCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Inorrectos_vehiculo_valor_mayor_50000() {
        assertFalse(new Bien("vehiculo",60000).EsUnBienCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Inorrectos_vehiculo_valor_menor_0() {
        assertFalse(new Bien("vehiculo",-60000).EsUnBienCorrecto());
    }
    @Test
    public void Bien_Con_Datos_Inorrectos_nombre_distinto_vivienda_vehiculo() {
        assertFalse(new Bien("",50000).EsUnBienCorrecto());
    }
    @Test
    public void Aseguradora_Mafro_Correcto_5Porciento() {
        assertEquals(1000, new Mafro(new Bien("vehiculo",20000),new Cliente(2009,20000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_Mafro_Correcto_2Porciento() {
        assertEquals(4000.18, new Mafro(new Bien("vivienda",200009),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_Mafro_Correcto_3Porciento() {
        assertEquals(3000, new Mafro(new Bien("vivienda",100000),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    
    
    
    @Test
    public void Aseguradora_LineaIndirecta_Correcto_4Porciento_vehiculo() {
        assertEquals(400, new LineaIndirecta(new Bien("vehiculo",10000),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_LineaIndirecta_Correcto_4Porciento_vivienda() {
        assertEquals(800, new LineaIndirecta(new Bien("vivienda",20000),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_LineaIndirecta_Correcto_6Porciento() {
        assertEquals(1800, new LineaIndirecta(new Bien("vehiculo",30000),new Cliente(1900,10000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_LineaIndirecta_Correcto_3Porciento() {
        assertEquals(3000, new LineaIndirecta(new Bien("vehiculo",100000),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    
    
    
    @Test
    public void Aseguradora_Adesles_Correcto_6Porciento_vehiculo_menor_20() {
        assertEquals(600, new Adesles(new Bien("vehiculo",10000),new Cliente(2009,10000)).CalculaImporte(),0.01);
    }
    @Test
    public void Aseguradora_Adesles_Correcto_6Porciento_vehiculo_mayor_60() {
        assertEquals(1200, new Adesles(new Bien("vehiculo",20000),new Cliente(1900,10000)).CalculaImporte(),0.01);
    }

    @Test
    public void Aseguradora_Adesles_Correcto_2Porciento() {
        assertEquals(2000, new Adesles(new Bien("vivienda",100000),new Cliente(1940,10000)).CalculaImporte(),0.01);
    }
    
    @Test
    public void LineaIndirecta_900_9() {
        assertEquals( "|LineaIndirecta|900.0|9|", new OfrecerOfertaMasVentajosa().OfertaMasVentajosaPruebas(new Cliente(2005,15000), new Bien("vehiculo",30000)));
    }
    
}
