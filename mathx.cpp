#include "mathx.hpp"

namespace mathx {

// Construtores
Rational::Rational(long n) {
    value = { n, 1 };
}

Rational::Rational(long num, long den) {
    if (den == 0) throw std::invalid_argument("The denominator cannot be zero");
    if (den < 0) {
        num = -num;
        den = -den;
    }
    reduce(num, den);
    value = {num, den};
}

Rational::Rational(double input) {
    long integral;
    if (input >= 0.0)
        integral = static_cast<long>(input);
    else
        integral = static_cast<long>(input) - (input != static_cast<long>(input) ? 1 : 0);

    double frac = input - integral;
    long frac_num = static_cast<long>(frac * global_precision + (frac >= 0 ? 0.5 : -0.5));
    long denom = global_precision;
    long final_numerator = integral * denom + frac_num;
    reduce(final_numerator, denom);
    value = { final_numerator, denom };
}

// Impressao
std::ostream& operator<<(std::ostream& os, const Rational& r) {
    if (r.value.second == 1) {
        os << r.value.first;
    } else {
        os << r.value.first << "/" << r.value.second;
    }
    return os;
}

// Metodos
void Rational::reduce(long &numerator, long &denominator) {
    long divisor = std::gcd(numerator, denominator);
    numerator /= divisor;
    denominator /= divisor;
}

// Operadores
Rational Rational::operator+(const Rational& other) const {
    long num = value.first * other.value.second + other.value.first * value.second;
    long den = value.second * other.value.second;
    return Rational(num, den);
}

Rational Rational::operator-(const Rational& other) const {
    long num = value.first * other.value.second - other.value.first * value.second;
    long den = value.second * other.value.second;
    return Rational(num, den);
}

Rational Rational::operator*(const Rational& other) const {
    long num = value.first * other.value.first;
    long den = value.second * other.value.second;
    return Rational(num, den);
}

Rational Rational::operator/(const Rational& other) const {
    if (other.value.first == 0) throw std::invalid_argument("Division by zero");
    long num = value.first * other.value.second;
    long den = value.second * other.value.first;
    return Rational(num, den);
}

} // namespace mathx

