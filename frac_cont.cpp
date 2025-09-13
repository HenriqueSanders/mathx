#include <iostream>
#include <vector>
#include <stdio.h>
#include "mathx.hpp"

using namespace mathx;

long precisao = 1000000;

Rational fractionFromVector(const std::vector<long>& vec) {
    if (vec.empty()) return Rational(0,1);

    Rational p(vec.back(), 1);

    for (int i = vec.size() - 2; i >= 0; i--) {
        p = Rational(p.den(),p.num()) + Rational(vec[i], 1);
    }

    return p;
}

std::vector<long> continuedFractionCoefficients(double x) {
    std::vector<long> coeffs;
    double tol = 1.0 / precisao;
    double original = x, erro;

    while (true) {
        long a = static_cast<long>(std::floor(x));
        coeffs.push_back(a);

        Rational p = fractionFromVector(coeffs);
        erro = std::abs((double)p.num() / (double)p.den() - original);
        if (erro < tol) break;

        double frac = x - a;
        if (frac == 0.0) break; // número racional exato
        x = 1.0 / frac;
    }

    return coeffs;
}



int main() {
    double x = 3.141592653589793;
    std::vector<long> coeffs = continuedFractionCoefficients(x);

    // std::cout << "Coeficientes da fração contínua de " << x << ":\n";
    for (long c : coeffs) {
        // std::cout << c << " ";
    }
    // std::cout << "\n";

    Rational a = fractionFromVector(coeffs);
    printf("numero = %.20f\n",x);
    std::cout << "novo algoritmo:" << a << std::endl;
    set_global_precision(7);
    Rational b = Rational(3.141592653589793);
    std::cout << "velho algoritmo:" << b << std::endl;
    return 0;
}

