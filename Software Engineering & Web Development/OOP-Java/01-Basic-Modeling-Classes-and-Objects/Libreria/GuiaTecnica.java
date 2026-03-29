import java.lang.*;
public class GuiaTecnica implements Destacable{
	private String nombre;
	private int precio;
	private int paginas;
	public GuiaTecnica(String n, int pr, int pg){
		this.nombre = n;
		this.precio = pr;
		this.paginas = pg;
	}
	public String obtenerTitulo(){
		return this.nombre+"-";
	}
	public Boolean esDestacado() {
		if (this.paginas>=200){
			return  true;
		}
		else{
			return false;
		}
	}
}

