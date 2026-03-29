/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package gimnasiopokemon;

/**
 *
 * @author alumno
 */
public class GimnasioPokemon {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Pokemon[] pokemones = new Pokemon[5];
        pokemones[0] = new Pokemon("Pikachu", 100, new Armadura(3, "oro"), new Complementos[]{new Escudo(10)});
        pokemones[1] = new Pokemon("Charmander", 250, new Armadura(4, "plata"), new Complementos[]{new Escudo(10), new Botas(40), new Lanzas(2)});
        pokemones[2] = new Pokemon("Bulbasur", 0, new Armadura(2, "oro"));
        pokemones[3] = new Legendario("Riolu", 100, 1, new Armadura(3, "oro"), new Complementos[]{new Escudo(10), new Lanzas(2)});
        pokemones[4] = new Legendario("Bagon", 250, 2, new Armadura(4, "plata"));

        Gimnasio gimnasio = new Gimnasio(pokemones);
        gimnasio.entrenar();
    }

}
