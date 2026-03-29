package constraint;
/**
 *
 * @author MAZ
 */
import cnfcomponents.BooleanLiteral;
import static cnfcomponents.BooleanOperators.AND;
import static cnfcomponents.BooleanOperators.OR;
import cnfcomponents.BooleanVariable;
import cnfcomponents.CNFBooleanFormula;
import cnfcomponents.DisjunctiveBooleanClause;
import java.util.List;

public interface CardinalityConstraints {

  public void atMost (final int k,
                      final List<BooleanLiteral> literals,
                      final CNFBooleanFormula phi);
  
  public void atMost1 (final List<BooleanLiteral> literals,
                       final CNFBooleanFormula phi);
  
  public void atLeast (final int k,
                       final List<BooleanLiteral> literals,
                       final CNFBooleanFormula phi);
  
  default public void atLeast1 (final List<BooleanLiteral> literals,
                                final CNFBooleanFormula phi) {
    phi.addClause(new DisjunctiveBooleanClause(literals));
  }
  
  default public void exactly (final int k,
                               final List<BooleanLiteral> literals,
                               final CNFBooleanFormula phi) {
    if (k != 1) {
      atMost(k, literals, phi);
      atLeast(k, literals, phi);
    } else
      exactly1(literals, phi);
  }
  
  default public void exactly1 (final List<BooleanLiteral> literals,
                                final CNFBooleanFormula phi) {
    atLeast1(literals, phi);
    atMost1(literals, phi);
  }
  
  public BooleanVariable atMostR (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable atMost1R (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable atLeastR (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
 
  default public BooleanVariable atLeast1R (final List<BooleanLiteral> literals,
                                            final CNFBooleanFormula phi) {
    return OR(phi, literals);
  }

  default public BooleanVariable exactly1R (final List<BooleanLiteral> literals,
                                            final CNFBooleanFormula phi) {
    final BooleanLiteral l1 = atLeast1R(literals, phi).getPositiveLiteral();
    final BooleanLiteral l2 = atMost1R(literals, phi).getPositiveLiteral();
    return AND(phi, l1, l2);
  }

  default public BooleanVariable exactlyR (final int k,
                                           final List<BooleanLiteral> literals,
                                           final CNFBooleanFormula phi) {
    if (k != 1) {
      final BooleanLiteral l1 = atMostR(k, literals, phi).getPositiveLiteral();
      final BooleanLiteral l2 = atLeastR(k, literals, phi).getPositiveLiteral();
      return AND(phi, l1, l2);
    } else
      return exactly1R(literals, phi);
  }  

}