#include <iostream>
#include "mathx.hpp"

using namespace mathx;

int main() {
    std::vector<Rational> linha1 = {2, 1};
    std::vector<Rational> linha2 = {1, 3};
    std::vector<Rational> linha3 = {1, 1};
    std::vector<Rational> b = {5, 5, 3};

    Matrix A({linha1,linha2,linha3});


    std::cout << "Matriz A inicial:\n" << A << std::endl;
    std::cout << "Vetor b inicial:\n";
    printVector(b);

    auto [A_escalonada, b_solucoes] = gaussJordanSolve(A, b);

    std::cout << "\nMatriz A escalonada:\n" << A_escalonada << std::endl;
    std::cout << "\nVetor b final (soluções):\n";
    printVector(b_solucoes);
    return 0;
}



