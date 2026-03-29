#include "colaPrioridades.h"
#include <stdio.h>

int main(int argc, char const *argv[])
{
    int tipo_pedido, n_pedido=1, salida=0, n_lote=1;
    tipoCola c;
    nuevaCola( &c );
    do {
        printf("Introduce pedido %d: \n", n_pedido);
        printf(" Pulsa 0 para pedido de plata\n");
        printf(" Pulsa 1 para pedido de oro\n");
        printf(" Pulsa 2 para no admitir nuevos pedidos hoy\n");
        printf("Opción: ");
        scanf("%d", &tipo_pedido);
        
        switch (tipo_pedido) {
            case 0:
                if( c.n_secundarios < 7)
                    encolar(&c, n_pedido, false);
                else 
                    if(c.n_prioritarios < 3)
                        encolar(&c, n_pedido, false);
                break;

            case 1:
                encolar(&c, n_pedido, true);
                break;

            default:
                salida=1;
                break;
        }
        if((c.n_prioritarios + c.n_secundarios) == 10 || c.n_prioritarios == 3 || salida) {
            printf("Se ha producido el lote %d. Los pedidos producidos han sido: \n", n_lote);
            while( !esNulaCola( c ) ) {
                printf("Pedido: %d\n", frente( c ));
                desencolar( &c );
            }
            n_lote++;
        }
        n_pedido++;
    } while( !salida );
    return 0;
}
