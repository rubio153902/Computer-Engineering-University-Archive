package constraint;
/**
 *
 * @author MAZ
 */
import cnfcomponents.BooleanLiteral;
import cnfcomponents.BooleanVariable;
import cnfcomponents.CNFBooleanFormula;
import java.util.List;

public interface CardinalityConstraints {

  public void atMost (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public void atMost1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public void atLeast (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public void atLeast1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public void exactly (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public void exactly1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  
  public BooleanVariable atMostT (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable atMost1T (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable atLeastT (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable atLeast1T (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable exactlyT (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi);
  public BooleanVariable exactly1T (final List<BooleanLiteral> literals, final CNFBooleanFormula phi);  

}