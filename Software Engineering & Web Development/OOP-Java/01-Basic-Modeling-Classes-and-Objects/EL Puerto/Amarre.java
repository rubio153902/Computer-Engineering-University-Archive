public class Amarre {
    private Barco barco;
    private int numDias;

    public Amarre(Barco barco, int numDias) {
        this.barco = barco;
        this.numDias = numDias;
    }

    public double calcularCosteAmarre() {
        return barco.calcularCosteDiario() * this.numDias;
    }
}
