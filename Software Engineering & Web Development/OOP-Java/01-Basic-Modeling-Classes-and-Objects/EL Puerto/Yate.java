import java.lang.*;
public class Yate extends Barco{
	private int NumDias;
	
	public Yate(double eslora, int numCamarotes){
		super(eslora, numCamarotes);

	}
	public double calcularCosteDiario() {
        return super.calcularCosteDiario()+10000;
    }


}
