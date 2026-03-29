public class EjecutorPuerto {
    public static void main(String[] args) {
        Puerto puerto = new Puerto(4);
        Barco barco1 = new Barco(20, 1);
        Barco barco2 = new Velero(25, 1, 2);
        Barco barco3 = new Yate(40, 2);
        Barco barco4 = new Barco(10, 1);

        puerto.asignarAmarre(0, barco1, 10);
        puerto.asignarAmarre(1, barco2, 15);
        puerto.asignarAmarre(2, barco3, 25);
        puerto.asignarAmarre(3, barco4, 5);

        double gananciasTotales = puerto.calcularGananciasTotales();
        System.out.println("Las ganancias totales del puerto son: €" + gananciasTotales);
    }
}
