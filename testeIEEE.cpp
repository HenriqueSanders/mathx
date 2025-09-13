#include <iostream>

int main() {
    double x , y , z;
    x = 0.1;
    y = 0.2;
    z = 1.0/3.0;

    // Teste 1: Comparação direta
    if (x + y == 0.3)
        printf("Teste 1: iguais\n");
    else
        printf("Teste 1: diferentes\n");

    // Teste 2: Impressão dos valores armazenados
    printf("Teste 2:\n");
    printf("x = %.20f\n", x);
    printf("y = %.20f\n", y);
    printf("z = %.20f\n", z);

    // Teste 3: Propagação do erro em expressão
    printf("Teste 3:\n");
    printf("x + y + 3z = %.20f\n", x + y + z + z + z);
    printf("x + 3z = %.20f\n", x + z + z + z);

    return 0;
}


