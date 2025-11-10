#include <iostream>
#include "mathx.hpp"

using namespace mathx;

int main(){
    Rational x(0.1);
    Rational y(0.2);
    Rational z(1.0,3.0);

    // Teste 1: Comparação direta
    if (x + y == Rational(0.3))
        std::cout << "Teste 1: iguais" << std::endl;
    else
        std::cout << "Teste 1: diferentes" << std::endl;

    // Teste 2: Impressão dos valores armazenados
    std::cout << "Teste 2:" << std::endl;
    std::cout << "x = " << x << std::endl;
    std::cout << "y = " << y << std::endl;
    std::cout << "z = " << z << std::endl;

    // Teste 3: Propagação do erro em expressão
    std::cout << "Teste 3:" << std::endl;
    std::cout << "x + y + 3z = " << (x + y + z + z + z) << std::endl;
    std::cout << "x + 3z = " << (x + z + z + z) << std::endl;

    return 0;
}
