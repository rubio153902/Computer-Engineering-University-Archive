/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hospital;

import java.util.Scanner;

/**
 *
 * @author alumno
 */
public class VistaConsola implements IVistaAdmision{
    private final String ANSI_PURPLE = "\u001B[35m";
    private final String ANSI_RESET = "\u001B[0m";
    private final Scanner scanner = new Scanner(System.in);
    
    @Override
    public String consultarNombre() {
        System.out.print(ANSI_PURPLE + "//Nombre> " + ANSI_RESET);
        String nombre = scanner.nextLine();
        return nombre;
    }
    @Override
    public String consultarApellido() {
        System.out.print(ANSI_PURPLE + "//Apellido> " + ANSI_RESET);
        String apellido = scanner.nextLine();
        return apellido;
    }
    @Override
    public Integer consultarAnnoNacimiento() {
        System.out.print(ANSI_PURPLE + "//Año de Nacimiento> " + ANSI_RESET);
        String respuesta = scanner.nextLine();
        return Integer.parseInt(respuesta);
    }
    @Override
    public String[] consultarSintomas() {
        //ToDo. Aquí su código
        System.out.print(ANSI_PURPLE + "//Escribe los sintomas en una fila separados por espacios> " + ANSI_RESET);
        String SintomasFila = scanner.nextLine();
        String[] Sintomas = SintomasFila.split("\\s+");
        return Sintomas;
    }
    @Override
    public Boolean continuaRegistro() {
        System.out.print(ANSI_PURPLE + "//Desea registar paciente (s/n)> " +
        ANSI_RESET);
        String respuesta = scanner.nextLine();
        return respuesta.equals("S") || respuesta.equals("s");
    }
    @Override
    public void mostrarEnListado(String linea) {
        System.out.println("* " + linea);
    }
}
