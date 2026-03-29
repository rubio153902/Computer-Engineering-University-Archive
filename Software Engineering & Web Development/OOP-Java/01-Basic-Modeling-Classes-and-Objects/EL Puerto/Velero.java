import java.lang.*;
public class Velero extends Barco{
	private int mastiles;
	
	public Velero(double eslora, int numCamarotes, int mastiles){
		super(eslora, numCamarotes);
		this.mastiles = mastiles;
		
	}
	public double calcularCosteDiario() {
        return super.calcularCosteDiario()+15*mastiles;
    }

}
