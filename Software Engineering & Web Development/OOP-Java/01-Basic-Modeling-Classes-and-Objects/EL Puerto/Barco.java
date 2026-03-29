import java.lang.*;
public class Barco{
	private double eslora;
    private int numCamarotes;

    public Barco(double eslora, int numCamarotes) {
        this.eslora = eslora;
        this.numCamarotes = numCamarotes;
    }

    public double calcularCosteDiario() {
        return (this.eslora * 10) + (this.numCamarotes * 5);
    }
	
}
