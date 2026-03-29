import java.lang.*;
public class Ensayo implements Destacable{
	private String nombre;
	private int precio;
	private int paginas;
	public Ensayo(String n, int pr, int pg){
		this.nombre = n;
		this.precio = pr;
		this.paginas = pg;
	}
	public String obtenerTitulo(){
		return this.nombre+"-";
	}
	public Boolean esDestacado() {
		if (this.precio<=20){
			return  true;
		}
		else{
			return false;
		}
	}
}
