#include <iostream>
#include "mathx.hpp"

using namespace mathx;

int main() {
    std::vector<Rational> col11 = { Rational(1), Rational(2), Rational(3) };
    std::vector<Rational> col21 = { Rational(4), Rational(5), Rational(6) };
    std::vector<Rational> col31 = { Rational(7), Rational(8), Rational(9) };

    std::vector<Rational> col12 = { Rational(1), Rational(0), Rational(0) };
    std::vector<Rational> col22 = { Rational(0), Rational(2), Rational(0) };
    std::vector<Rational> col32 = { Rational(0), Rational(0), Rational(1) };

    Matrix m({col11, col21, col31});
    Matrix n({col12, col22, col32});

    Matrix o = m * Rational(1,2);

    std::cout << m << std::endl;
    std::cout << n*m << std::endl;
    std::cout << o << std::endl;
    o.transpose();
    std::cout << o << std::endl;

    return 0;
}
