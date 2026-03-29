/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package ejecutorofertamasventajosa;

/**
 *
 * @author alumno
 */
public class OfrecerOfertaMasVentajosa {
    
    
    public String OfertaMasVentajosa(){
        Presentador presentador = new Presentador();
        Cliente cliente = presentador.SolicitaDatosCliente();
        Bien bien = presentador.SolicitaDatosBien();
        Aseguradoras[] Agentes = new Aseguradoras[3];
        Agentes[0] = new Mafro(bien, cliente);
        Agentes[1] = new LineaIndirecta(bien, cliente);
        Agentes[2] = new Adesles(bien, cliente);
        return ComparaOfertas(Agentes);
    }
    private String ComparaOfertas(Aseguradoras[] Agentes){
        Aseguradoras AgenteMejorOferta = Agentes[0];
        for(int i=1; i<3;i++){
            if(AgenteMejorOferta.CalculaImporte() > Agentes[i].CalculaImporte()){
               AgenteMejorOferta = Agentes[i]; 
            }
            else if((AgenteMejorOferta.CalculaImporte() == Agentes[i].CalculaImporte()) && (AgenteMejorOferta.CalculaComision() < Agentes[i].CalculaComision())){
                AgenteMejorOferta = Agentes[i]; 
            }
        }
        return "|" + AgenteMejorOferta.getClass().getSimpleName() + "|" +  AgenteMejorOferta.CalculaImporte() + "|" + AgenteMejorOferta.CalculaComision() + "|";
    }
    
    public String OfertaMasVentajosaPruebas(Cliente cliente, Bien bien){
        Aseguradoras[] Agentes = new Aseguradoras[3];
        Agentes[0] = new Mafro(bien, cliente);
        Agentes[1] = new LineaIndirecta(bien, cliente);
        Agentes[2] = new Adesles(bien, cliente);
        return ComparaOfertas(Agentes);
    }

        
    
}
