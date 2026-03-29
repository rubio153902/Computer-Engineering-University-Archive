package constraint;
/**
 *
 * @author JR
 */
import java.util.ArrayList;
import java.util.List;
//
import cnfcomponents.CNFBooleanFormula;
import cnfcomponents.DisjunctiveBooleanClause;
import cnfcomponents.BooleanLiteral;
import cnfcomponents.BooleanVariable;
//
public class SCE implements CardinalityConstraints {
    
    @Override
    public void atMost (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi) {

      final int n = literals.size();

      if (n > 0) { // A lo sumo k de 0 literales es de cumplimiento trivial

        if (k == 0) {

          // A lo sumo 0 ovejas blancas == al menos n ovejas negras
          for(BooleanLiteral l : literals){
              phi.addClause(new DisjunctiveBooleanClause(l.not()));
          }

        } else if (k == 1) {

          atMost1(literals, phi);

        } else if ((k > 1) && (k < (n - 1))) { 

          final RMatrix R = new RMatrix(n - 1, k, phi);

          // Codificación del artículo

          // (1)
          for(int i = 1 ; i < n ; ++i){
              BooleanLiteral Li = literals.get(i - 1); // i - 1
              BooleanLiteral Ri1 = R.getPositiveLiteral(i, 1);
              phi.addClause(new DisjunctiveBooleanClause(Li.not(), Ri1));

          }

          // (2)
          for(int j = 2 ; j <= k ; ++j){
              BooleanLiteral R1j = R.getNegativeLiteral(1, j);
              phi.addClause(new DisjunctiveBooleanClause(R1j));
          }

          // (3)
          for(int i = 2 ; i < n ; ++i){
              for(int j = 1 ; j <= k ; ++j){
                  BooleanLiteral NRij = R.getNegativeLiteral(i - 1, j);
                  BooleanLiteral Rij = R.getPositiveLiteral(i, j);
                  phi.addClause(new DisjunctiveBooleanClause(NRij, Rij));
              }

          }
          // (4)
          for(int i = 2 ; i < n ; ++i){
              BooleanLiteral Li = literals.get(i - 1); // i - 1
              for(int j = 2 ; j <= k ; ++j){
                  BooleanLiteral NRij = R.getNegativeLiteral(i - 1, j - 1);
                  BooleanLiteral Rij = R.getPositiveLiteral(i, j);
                  phi.addClause(new DisjunctiveBooleanClause(Li.not(), NRij, Rij));
              }
          }
          // (5)
          for(int i = 2 ; i <= n ; ++i){
              BooleanLiteral Li = literals.get(i-1); // i - 1
              BooleanLiteral Ri1 = R.getNegativeLiteral(i - 1, k);
              phi.addClause(new DisjunctiveBooleanClause(Li.not(), Ri1));

          }

        } else if (k == (n - 1)) {

          // A lo sumo n - 1 ovejas blancas == al menos 1 oveja negra
          final List<BooleanLiteral> negated = new ArrayList<>();
          for(final BooleanLiteral l : literals){
              negated.add(l.not());
          }
          phi.addClause(new DisjunctiveBooleanClause(negated));

        } else if (k >= n) {

          // Cuando k >= n, se cumple trivialmente a lo sumo k de un total de n.
          // Se queda vacío.

        }

      }

    }

    @Override
    public void atMost1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi) {

      final int n = literals.size();

      if (n > 0) {

        final RMatrix R = new RMatrix(n - 1, 1, phi);

        // Condiciones simplificadas del artículo; en
        // concreto, desaparecen las cláusulas (2) y (4).
        // (1)
          for(int i = 1 ; i < n ; ++i){
              BooleanLiteral Li = literals.get(i - 1); // i - 1
              BooleanLiteral Ri1 = R.getPositiveLiteral(i, 1);
              phi.addClause(new DisjunctiveBooleanClause(Li.not(), Ri1));

          }



          // (3)
          for(int i = 2 ; i < n ; ++i){
            BooleanLiteral NRij = R.getNegativeLiteral(i - 1, 1);
            BooleanLiteral Rij = R.getPositiveLiteral(i, 1);
            phi.addClause(new DisjunctiveBooleanClause(NRij, Rij));
          }


          // (5)
          for(int i = 2 ; i <= n ; ++i){
              BooleanLiteral Li = literals.get(i - 1); 
              BooleanLiteral Ri1 = R.getNegativeLiteral(i - 1, 1);
              phi.addClause(new DisjunctiveBooleanClause(Li.not(), Ri1));

          }

      }

    }

    @Override
    public void atLeast (final int k, final List<BooleanLiteral> literals, final CNFBooleanFormula phi) {

      final int n = literals.size();

      if (k > 0) { // k == 0 es de cumplimiento trivial

        if ((k > n) || (n == 0)) {
          throw new IllegalArgumentException("Restricción insatisfacible");
        }

        if (n > 0) {

          if (k == 1) {

            atLeast1(literals, phi);

          } else if ((k > 1) && (k < n)) {

            // Al menos k ovejas blancas == a lo sumo n - k ovejas negras
            final List<BooleanLiteral> negated = new ArrayList<>();
            for(final BooleanLiteral x : literals){
                negated.add(x.not());
            }
            atMost(n - k, negated, phi);


          } else if (k == n) {

            // Al menos n de n literales es exigir que se cumplan todos.
            for(final BooleanLiteral l : literals){
              phi.addClause(new DisjunctiveBooleanClause(l));
            }
          }

        }

      }

    }
    public void exactly1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi) {
        atLeast1(literals, phi);
        atMost1(literals, phi);
    }

    @Override
    public void atLeast1 (final List<BooleanLiteral> literals, final CNFBooleanFormula phi) {
        phi.addClause(new DisjunctiveBooleanClause(literals));
    }

    @Override
    public void exactly(int k, List<BooleanLiteral> literals, CNFBooleanFormula phi) {
        if (k != 1) {
            atMost(k, literals, phi);
            atLeast(k, literals, phi);
        } else
            exactly1(literals, phi);
    }
  
  static private final class RMatrix {

    final BooleanVariable[][] pool;
    final int n;
    final int k;

    RMatrix (final int n, final int k, final CNFBooleanFormula phi) {

      this.n = n;
      this.k = k;
      pool = new BooleanVariable[n][k];

      int index = 0;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < k; ++j) {

          ++index;
          final String name = Integer.toString(index);
          pool[i][j] = phi.newVariable(name);

        }
      }

    }

    BooleanVariable setVariable (final int i, final int j, final BooleanVariable v) {
      if ( (i < 1) || (n < i) || (j < 1) || (k < j))
        throw new IllegalArgumentException();
      return pool[i - 1][j - 1] = v;
    }

    BooleanVariable getVariable (final int i, final int j) {
      if ( (i < 1) || (n < i) || (j < 1) || (k < j))
        throw new IllegalArgumentException();      
      return pool[i - 1][j - 1];
    }

    BooleanLiteral getPositiveLiteral (final int i, final int j) {
      if ( (i < 1) || (n < i) || (j < 1) || (k < j))
        throw new IllegalArgumentException();      
      return pool[i - 1][j - 1].getPositiveLiteral();
    }

    BooleanLiteral getNegativeLiteral (final int i, final int j) {
      if ( (i < 1) || (n < i) || (j < 1) || (k < j))
        throw new IllegalArgumentException();      
      return pool[i - 1][j - 1].getNegativeLiteral();
    }

  }
  
}