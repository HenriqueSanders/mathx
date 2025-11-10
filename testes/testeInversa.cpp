#include <iostream>
#include "mathx.hpp"

using namespace mathx;

int main() {
    std::vector<Rational> linha1 = {1, 0, 1};
    std::vector<Rational> linha2 = {1, 1, 0};
    std::vector<Rational> linha3 = {0, 1, 1};
    Matrix A({linha1, linha2, linha3});

    std::vector<Rational> vetor1 = {2,0,0};
    std::vector<Rational> vetor2 = {1,0,3};
    std::vector<Rational> vetor3 = {-1,1,4};
    Matrix B({vetor1,vetor2,vetor3});

    A.transpose();
    B.transpose();

    std::cout << "Matriz A:\n" << A << std::endl;

    Matrix A_inv = invertMatrix(A);

    std::cout << "Matriz inversa A^-1:\n" << A_inv << std::endl;

    Matrix escalares = A_inv * B;

    std::cout << "Matriz de escalares:\n" << escalares << std::endl;

    return 0;
}
