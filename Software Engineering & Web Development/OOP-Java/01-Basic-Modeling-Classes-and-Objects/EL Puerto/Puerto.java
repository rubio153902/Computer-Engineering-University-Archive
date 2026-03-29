public class Puerto {
    private Amarre[] amarres;

    public Puerto(int numAmarres) {
        amarres = new Amarre[numAmarres];
    }

    public void asignarAmarre(int numeroAmarre, Barco barco, int numDias) {
        if (numeroAmarre >= 0 && numeroAmarre < amarres.length) {
            amarres[numeroAmarre] = new Amarre(barco, numDias);
        } else {
            System.out.println("El número de amarre es inválido.");
        }
    }

    public double calcularGananciasTotales() {
        double gananciasTotales = 0;
        for (Amarre amarre : amarres) {
            if (amarre != null) {
				
                gananciasTotales += amarre.calcularCosteAmarre();
            }
        }
        return gananciasTotales;
    }
}
