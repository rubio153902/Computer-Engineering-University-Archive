SEPARADORES             [\t \n]
LETRA                   [a-zA-Z]
CIFRA                   [0-9]
LETRA_CIFRA             ({LETRA}|{CIFRA})
L_ENTERO                [+-]?[0-9]+([eE][+]?[1-9][0-9]*)?
L_RIAL                  ([+-]?[0-9]+(\.[0-9]+)?([eE][+-]?[1-9][0-9]*)?)
L_CHAR                  \".\"
L_CADENA                '([^\\']|\\.)*'
L_PRECONDICION          (?i:\{prec:[^\}]*\})
L_POSTCONDICION         (?i:\{post:[^\}]*\})
L_COMMENT               (?i:\{([^\\}]|\\.)*\})
        //      AQUI HE CAMBIADO EN LETRA []{} peta
L_IDENTIFICADOR         {LETRA}{LETRA_CIFRA}*
R_ACC                   (?i:accion)
R_ALG                   (?i:algoritmo)
R_BUL                   (?i:booleano)
R_CAD                   (?i:cadena)
R_CHAR                  (?i:caracter)
R_ENTERO                (?i:entero)
R_REAL                  (?i:real)
R_CONST                 (?i:const)
R_CONT                  (?i:continuar)
R_DE                    (?i:de)
R_DEV                   (?i:dev)
R_DIV                   (?i:div)
R_ENT                   (?i:ent)
R_ENT_SAL               (?i:e\/s)
R_FACC                  (?i:faccion)
R_FALG                  (?i:falgoritmo)
R_FALSO                 (?i:falso)
R_FCONST                (?i:fconst)
R_FFUNCT                (?i:ffuncion)
R_FMIENTRAS             (?i:fmientras)
R_FPARA                 (?i:fpara)
R_FSI                   (?i:fsi)
R_FTIPO                 (?i:ftipo)
R_FTUPLA                (?i:ftupla)
R_FUNCT                 (?i:funcion)
R_FVAR                  (?i:fvar)
R_HACER                 (?i:hacer)
R_HASTA                 (?i:hasta)
R_MIENTRAS              (?i:mientras)
R_MOD                   (?i:mod)
R_NO                    (?i:no)
R_O                     (?i:o)
R_PARA                  (?i:para)
R_REF                   (?i:ref)
R_SAL                   (?i:sal)
R_SI                    (?i:si)
R_TABLA                 (?i:tabla)
R_TIPO                  (?i:tipo)
R_TUPLA                 (?i:tupla)
R_VAR                   (?i:var)
R_VERDADERO             (?i:verdadero)
R_Y                     (?i:y)
M_ASIGN                 :=
M_CS                    ;
M_SEPARADORES           ,
M_SUBRANGO              \.\.
M_DEF                   :
M_ENTONCES              ->
M_SINOSI                \[\]
M_IGUAL                 =
M_ARRAYINI              \[
M_ARRAYFIN              \]
M_OP_ADICION            \+|\-
M_OP_MULT               \*|\/|{R_DIV}|{R_MOD}
M_OPERADOR_LOGIC        <=|>=|>|<|<>






%%
{L_ENTERO}              printf("ESTO ES UN ENTERO: %s \n", yytext);
{L_RIAL}                printf("ESTO ES UN REAL: %s \n", yytext);
{L_CHAR}                printf("ESTO ES UN CARACTER: %s \n", yytext);
{L_CADENA}              printf("ESTO ES UNA CADENA: %s \n", yytext);
{L_PRECONDICION}        printf("ESTO ES UNA PRECONDICION: %s \n", yytext);
{L_POSTCONDICION}       printf("ESTO ES UNA POSTCONDICION: %s \n", yytext);
{L_COMMENT}             printf("ESTO ES UN COMENTARIO: %s \n", yytext);
{R_ACC}                 printf("ESTO ES UNA PALABRA RESERVADA (accion): %s \n", yytext);
{R_ALG}                 printf("ESTO ES UNA PALABRA RESERVADA (algoritmo): %s \n", yytext);
{R_BUL}                 printf("ESTO ES UNA PALABRA RESERVADA (booleano): %s \n", yytext);
{R_CAD}                 printf("ESTO ES UNA PALABRA RESERVADA (cadena): %s \n", yytext);
{R_CHAR}                printf("ESTO ES UNA PALABRA RESERVADA (caracter): %s \n", yytext);
{R_ENTERO}              printf("ESTO ES UNA PALABRA RESERVADA (entero): %s \n", yytext);
{R_REAL}                printf("ESTO ES UNA PALABRA RESERVADA (real): %s \n", yytext);
{R_CONST}               printf("ESTO ES UNA PALABRA RESERVADA (constante): %s \n", yytext);
{R_CONT}                printf("ESTO ES UNA PALABRA RESERVADA (continuar): %s \n", yytext);
{R_DE}                  printf("ESTO ES UNA PALABRA RESERVADA (de): %s \n", yytext);
{R_DEV}                 printf("ESTO ES UNA PALABRA RESERVADA (dev): %s \n", yytext);
{R_ENT}                 printf("ESTO ES UNA PALABRA RESERVADA (ent): %s \n", yytext);
{R_ENT_SAL}             printf("ESTO ES UNA PALABRA RESERVADA (e/s): %s \n", yytext);
{R_FACC}                printf("ESTO ES UNA PALABRA RESERVADA (faccion): %s \n", yytext);
{R_FALG}                printf("ESTO ES UNA PALABRA RESERVADA (falgoritmo): %s \n", yytext);
{R_FALSO}               printf("ESTO ES UNA PALABRA RESERVADA (falso): %s \n", yytext);
{R_FCONST}              printf("ESTO ES UNA PALABRA RESERVADA (fconst): %s \n", yytext);
{R_FFUNCT}              printf("ESTO ES UNA PALABRA RESERVADA (ffuncion): %s \n", yytext);
{R_FMIENTRAS}           printf("ESTO ES UNA PALABRA RESERVADA (fmientras): %s \n", yytext);
{R_FPARA}               printf("ESTO ES UNA PALABRA RESERVADA (fpara): %s \n", yytext);
{R_FSI}                 printf("ESTO ES UNA PALABRA RESERVADA (fsi): %s \n", yytext);
{R_FTIPO}               printf("ESTO ES UNA PALABRA RESERVADA (ftipo): %s \n", yytext);
{R_FTUPLA}              printf("ESTO ES UNA PALABRA RESERVADA (ftupla): %s \n", yytext);
{R_FUNCT}               printf("ESTO ES UNA PALABRA RESERVADA (funcion): %s \n", yytext);
{R_FVAR}                printf("ESTO ES UNA PALABRA RESERVADA (fvar): %s \n", yytext);
{R_HACER}               printf("ESTO ES UNA PALABRA RESERVADA (hacer): %s \n", yytext);
{R_HASTA}               printf("ESTO ES UNA PALABRA RESERVADA (hasta): %s \n", yytext);
{R_MIENTRAS}            printf("ESTO ES UNA PALABRA RESERVADA (mientras): %s \n", yytext);
{R_NO}                  printf("ESTO ES UNA PALABRA RESERVADA (no): %s \n", yytext);
{R_O}                   printf("ESTO ES UNA PALABRA RESERVADA (o): %s \n", yytext);
{R_PARA}                printf("ESTO ES UNA PALABRA RESERVADA (para): %s \n", yytext);
{R_REF}                 printf("ESTO ES UNA PALABRA RESERVADA (ref): %s \n", yytext);
{R_SAL}                 printf("ESTO ES UNA PALABRA RESERVADA (sal): %s \n", yytext);
{R_SI}                  printf("ESTO ES UNA PALABRA RESERVADA (si): %s \n", yytext);
{R_TABLA}               printf("ESTO ES UNA PALABRA RESERVADA (tabla): %s \n", yytext);
{R_TIPO}                printf("ESTO ES UNA PALABRA RESERVADA (tipo): %s \n", yytext);
{R_TUPLA}               printf("ESTO ES UNA PALABRA RESERVADA (tupla): %s \n", yytext);
{R_VAR}                 printf("ESTO ES UNA PALABRA RESERVADA (var): %s \n", yytext);
{R_VERDADERO}           printf("ESTO ES UNA PALABRA RESERVADA (verdadero): %s \n", yytext);
{R_Y}                   printf("ESTO ES UNA PALABRA RESERVADA (y): %s \n", yytext);
{M_ASIGN}               printf("ESTO ES UN SIMBOLO DE ASIGNACION: %s \n", yytext);
{M_CS}                  printf("ESTO ES UN SIMBOLO DE PUNTO Y COMA: %s \n", yytext);
{M_SEPARADORES}         printf("ESTO ES UN SIMBOLO SEPARADOR: %s \n", yytext);
{M_SUBRANGO}            printf("ESTO ES UN SIMBOLO DE SUBRANGO: %s \n", yytext);
{M_DEF}                 printf("ESTO ES UN SIMBOLO DE DEFINICION: %s \n", yytext);
{M_ENTONCES}            printf("ESTO ES UN SIMBOLO DE ENTONCES: %s \n", yytext);
{M_SINOSI}              printf("ESTO ES UN SIMBOLO DE SINOSI: %s \n", yytext);
{M_IGUAL}               printf("ESTO ES UN SIMBOLO DE IGUAL: %s \n", yytext);
{M_ARRAYINI}            printf("ESTO ES UN SIMBOLO DE INICIO DE ARRAY: %s \n", yytext);
{M_ARRAYFIN}            printf("ESTO ES UN SIMBOLO DE FIN DE ARRAY: %s \n", yytext);
{M_OP_ADICION}          printf("ESTO ES UN SIMBOLO OPERADOR ARITMETICO SUMA O RESTA: %s \n", yytext);
{M_OP_MULT}             printf("ESTO ES UN SIMBOLO OPERADOR ARITMETICO MULTIPLICACION/DIV/MOD: %s \n", yytext);
{M_OPERADOR_LOGIC}      printf("ESTO ES UN SIMBOLO OPERADOR LOGICO: %s \n", yytext);
{L_IDENTIFICADOR}       printf("ESTO ES UN IDENTIFICADOR: %s \n", yytext);
{SEPARADORES}           ;
.                       printf("otra cosa: %s \n", yytext);
%%
int main(int argc, char **argv){
        if(argc>1){
                yyin = fopen(argv[1],"r");
        }
        else{
                yyin = stdin;
        }
        yylex();
}









