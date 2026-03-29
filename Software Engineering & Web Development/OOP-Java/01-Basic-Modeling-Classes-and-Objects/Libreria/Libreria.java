import java.lang.*;
public class Libreria{
	Destacable[] destacables = new Destacable[5];
	public Libreria(){
		destacables[0] = new Ensayo("Clean Code",20,210);
		destacables[1] = new Ensayo("The Pragmatic Programmer",40,100);
		destacables[2] = new GuiaTecnica("Código Sostenible",30,250);
		destacables[3] = new Ensayo("The Mythical Mouth-Man",25,50);
		destacables[4] = new Ensayo("Extreme Programming",19,80);
	}
	public String Destacados(){
		String dest = "";
		for(Destacable destacable : destacables){
			if (destacable.esDestacado() == true){
				dest = dest + destacable.obtenerTitulo();
			}
		}
		return dest;
	}
}
