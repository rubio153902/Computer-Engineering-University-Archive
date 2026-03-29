package cnfcomponents;
/**
 *
 * @author MAZ
 */
import java.util.ArrayList;
import java.util.List;
//
public class BooleanOperators {
  
  static private BooleanVariable EQV (final CNFBooleanFormula phi,
                                      final BooleanLiteral l) {
    final BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l.not()));
    return s;
  }
  
  static public BooleanVariable NOT (final CNFBooleanFormula phi,
                                     final BooleanLiteral l) {
    // s <-> NOT l
    final BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l));
    return s; 
  }

  static public BooleanVariable OR (final CNFBooleanFormula phi,
                                    final BooleanLiteral l1,
                                    final BooleanLiteral l2) {
    // Cláusulas para operador OR de la tabla de la página 3.
    final BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l2.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1, l2));
    return s;
  }

  static public BooleanVariable OR (final CNFBooleanFormula phi,
                                    final List<BooleanLiteral> literals) {
    // Definición para operador OR de la página 6 (todos los casos).    
    
    final BooleanVariable s = phi.newVariable();
    if(literals.isEmpty()){
        phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral()));
    }else{
        
        List<BooleanLiteral> firstPart = new ArrayList<>();
        firstPart.add(s.getNegativeLiteral());
        firstPart.addAll(literals); // depende de lo eficiente que sea 
        phi.addClause(new DisjunctiveBooleanClause(firstPart));
        
        for(BooleanLiteral l : literals){
            // firspart.add(l) y luego hacer phi.addClause(new DisjunctiveBooleanClause(firstPart)); abajo
            phi.addClause(new DisjunctiveBooleanClause(l.not(), s.getPositiveLiteral()));
        }
    }
    
    return s;
  }

  static public BooleanVariable AND (final CNFBooleanFormula phi,
                                     final BooleanLiteral l1,
                                     final BooleanLiteral l2) {
    // Cláusulas para operador AND de la tabla de la página 3.
    final BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1));
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l2));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1.not(), l2.not()));
    return s;
  }

  static public BooleanVariable AND (final CNFBooleanFormula phi,
                                     final List<BooleanLiteral> literals) {
    // Definición para operador AND de la página 7 (todos los casos).   
    
    final BooleanVariable s = phi.newVariable();
    if(literals.isEmpty()){
        phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral()));
    }else{
        // ahora como no hay forma de negar la lista del tiron lo voy a hacer si como lo ha hecho MAZ en clase
        List<BooleanLiteral> secondPart = new ArrayList<>();
        secondPart.add(s.getPositiveLiteral());
        for(BooleanLiteral l : literals){
            secondPart.add(l.not()); 
            phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l));
        }
        phi.addClause(new DisjunctiveBooleanClause(secondPart));
        
    }
    return s;
  }
  
  static public BooleanVariable XOR (final CNFBooleanFormula phi,
                                     final BooleanLiteral l1,
                                     final BooleanLiteral l2) {
    // Definición para operador XOR de la página 8 (caso m = 2).
    final BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1, l2));
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1.not(), l2.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1, l2.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1.not(), l2));
    return s;
  }

  static public BooleanVariable XOR (final CNFBooleanFormula phi,
                                     final List<BooleanLiteral> literals) {
    // Definición para operador XOR de la página 8 (todos los casos).
    BooleanVariable s = phi.newVariable();
    if(literals.isEmpty()){
        phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral()));
    }else{
        s = EQV(phi, literals.get(0));
        for (int i = 1; i < literals.size(); i++) {
            s = XOR(phi, s.getPositiveLiteral(), literals.get(i));
        }
    }
    return s;
  }
  static public BooleanVariable EQV (final CNFBooleanFormula phi,
                                     final BooleanLiteral l1,
                                     final BooleanLiteral l2) {
    // Cláusulas para operador EQV de la tabla de la página 3.
    
    BooleanVariable s = phi.newVariable();
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1.not(), l2));
    phi.addClause(new DisjunctiveBooleanClause(s.getNegativeLiteral(), l1, l2.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1.not(), l2.not()));
    phi.addClause(new DisjunctiveBooleanClause(s.getPositiveLiteral(), l1, l2));
    return s;
  }
  
  static public BooleanVariable ITE (final CNFBooleanFormula phi,
                                     final BooleanLiteral p,
                                     final BooleanLiteral t,
                                     final BooleanLiteral f) {
    // Definición para operador ITE de la página 9.
    BooleanVariable s1 = AND(phi, p, t);
    BooleanVariable s2 = AND(phi, p.not(), f);
    BooleanVariable s = OR(phi, s1.getPositiveLiteral(), s2.getPositiveLiteral());    
    return s;
  }  
  
  // hacer la implicacion de la pag 3 es como llamar al metodo or con a.not(), b

}
