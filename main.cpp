#include "mathx.hpp"

using namespace mathx;

int main() {
    Rational a(0.25);
    Rational b(1,3);

    Rational soma = a + b;
    Rational sub  = a - b;
    Rational mult = a * b;
    Rational div  = a / b;

    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;

    std::cout << "a + b = " << soma << "\n";
    std::cout << "a - b = " << sub  << "\n";
    std::cout << "a * b = " << mult << "\n";
    std::cout << "a / b = " << div  << "\n";

    return 0;
}

