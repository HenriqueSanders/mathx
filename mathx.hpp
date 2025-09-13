#ifndef MATHX_HPP
#define MATHX_HPP

#include <iostream>
#include <utility>
#include <numeric>
#include <cmath>

namespace mathx {

// Controle de precisao
inline long global_precision = 100000;
inline void set_global_precision(long p) { global_precision = pow(10,p); }
inline long get_global_precision() { return global_precision; }

class Rational {
private:
    std::pair<long, long> value; // (numerador, denominador)
public:
    // Construtor para inteiro
    Rational(long n);
    Rational(int n) : Rational(static_cast<long>(n)) {}  // delega o construtor de int para double
    // Construtor para fracao
    Rational(long num, long den);
    // Construtor para double / float (usa global_precision para definir precisao da fracao)
    Rational(double num);
    // Metodos de acesso
    long num() const { return value.first; }
    long den() const { return value.second; }
    // Impressao
    friend std::ostream& operator<<(std::ostream& os, const Rational& r);
    // Metodos
    static void reduce(long &numerator, long &denominator);
    // Operadores aritmeticos
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;
};



} // namespace mathx

#endif

