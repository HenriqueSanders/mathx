#ifndef MATHEX_HPP
#define MATHEX_HPP

#include <iostream>
#include <vector>
#include <utility>
#include <numeric>
#include <stdexcept>
#include <cmath>


namespace mathx {

// =========================
// Classe Rational
// =========================

class Rational {
private:
    std::pair<long, long> value; // {numerador, denominador}
    static long global_precision; // precisão para convergentes de double
    void reduce(long &numerator, long &denominator); // simplifica fração

public:
    // Construtores
    Rational();
    Rational(long n);               // inteiro
    Rational(long num, long den);   // numerador/denominador
    Rational(double input);         // double para fração contínua
    Rational(int n) : Rational(static_cast<long>(n)) {}

    // Operadores
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;

    // Operadores relacionais
    bool operator==(const Rational& other) const;
    bool operator!=(const Rational& other) const;
    bool operator<(const Rational& other) const;
    bool operator>(const Rational& other) const;
    bool operator<=(const Rational& other) const;
    bool operator>=(const Rational& other) const;

    // Getters
    long num() const { return value.first; }
    long den() const { return value.second; }

    // Impressão
    friend std::ostream& operator<<(std::ostream& os, const Rational& r);

    // Configura precisão global para doubles
    static void set_global_precision(long p);
};

// =========================
// Classe Matrix
// =========================

class Matrix {
private:
    std::vector<std::vector<Rational>> data;
    size_t rows;
    size_t cols;

public:
    // Construtor
    Matrix() : rows(0), cols(0) {}
    Matrix(const std::vector<std::vector<Rational>>& rowsInput);

    // Acesso
    const std::vector<std::vector<Rational>>& getData() const;
    size_t numRows() const;
    size_t numCols() const;
    Rational& at(size_t i, size_t j);
    const Rational& at(size_t i, size_t j) const;

    // Operadores
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Rational& scalar) const;
    Matrix operator*(const Matrix& other) const;

    // Método
    void transpose(); // transposição de matriz

    // Impressão
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
};

std::pair<Matrix, std::vector<Rational>> gaussJordanSolve(
    const Matrix& A_input,
    const std::vector<Rational>& b_input
);

Matrix invertMatrix(const Matrix& A_input);

void printVector(const std::vector<Rational>& v);

} // namespace mathx

#endif // MATHEX_HPP
