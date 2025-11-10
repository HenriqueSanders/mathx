#include "mathx.hpp"

namespace mathx {

// =========================
// Implementação de Rational
// =========================

// Construtores

Rational::Rational() : value(0, 1) {
}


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

Rational::Rational(double input) : value(0,1) {
    if (input == 0.0) return;

    double x = input;
    double tol = 1.0 / global_precision;
    double original = input;

    long n2 = 0, n1 = 1;
    long d2 = 1, d1 = 0;
    long n = 0, d = 1;

    while (true) {
        long a = static_cast<long>(std::floor(x));
        n = a * n1 + n2;
        d = a * d1 + d2;

        double approx = static_cast<double>(n) / d;
        double erro = std::abs(approx - original);

        if (erro < tol) {
            value = { n, d };
            reduce(value.first, value.second);
            return;
        }

        double frac = x - a;

        x = 1.0 / frac;
        n2 = n1; n1 = n;
        d2 = d1; d1 = d;
    }
}

// Impressão
std::ostream& operator<<(std::ostream& os, const Rational& r) {
    if (r.value.second == 1) {
        os << r.value.first;
    } else {
        os << r.value.first << "/" << r.value.second;
    }
    return os;
}

// Redução
void Rational::reduce(long &numerator, long &denominator) {
    long divisor = std::gcd(numerator, denominator);
    numerator /= divisor;
    denominator /= divisor;
}

// Operadores Funcionais
Rational Rational::operator+(const Rational& other) const {
    return Rational(value.first*other.value.second + other.value.first*value.second,
                    value.second*other.value.second);
}

Rational Rational::operator-(const Rational& other) const {
    return Rational(value.first*other.value.second - other.value.first*value.second,
                    value.second*other.value.second);
}

Rational Rational::operator*(const Rational& other) const {
    return Rational(value.first*other.value.first, value.second*other.value.second);
}

Rational Rational::operator/(const Rational& other) const {
    if (other.value.first == 0) throw std::invalid_argument("Division by zero");
    return Rational(value.first*other.value.second, value.second*other.value.first);
}

// Operadores Relacionais
bool Rational::operator==(const Rational& other) const {
    return value.first == other.value.first && value.second == other.value.second;
}

bool Rational::operator!=(const Rational& other) const {
    return !(*this == other);
}

bool Rational::operator<(const Rational& other) const {
    return value.first*other.value.second < other.value.first*value.second;
}

bool Rational::operator>(const Rational& other) const {
    return value.first*other.value.second > other.value.first*value.second;
}

bool Rational::operator<=(const Rational& other) const {
    return !(*this > other);
}

bool Rational::operator>=(const Rational& other) const {
    return !(*this < other);
}

long Rational::global_precision = 100000;

void Rational::set_global_precision(long p){
    global_precision = pow(10,p);
}

// =========================
// Implementação de Matrix
// =========================

Matrix::Matrix(const std::vector<std::vector<Rational>>& rowsInput) {
    if (rowsInput.empty()) {
        rows = 0;
        cols = 0;
        return;
    }

    rows = rowsInput.size();
    cols = rowsInput[0].size();

    for (const auto& row : rowsInput)
        if (row.size() != cols)
            throw std::invalid_argument("All rows must have the same number of elements");

    data = rowsInput;
}

// Métodos de acesso
const std::vector<std::vector<Rational>>& Matrix::getData() const {
    return data;
}

size_t Matrix::numRows() const { return rows; }
size_t Matrix::numCols() const { return cols; }

Rational& Matrix::at(size_t i, size_t j) {
    if (i >= rows || j >= cols) throw std::out_of_range("Index out of limit");
    return data[i][j];
}

const Rational& Matrix::at(size_t i, size_t j) const {
    if (i >= rows || j >= cols) throw std::out_of_range("Index out of limit");
    return data[i][j];
}

// Impressão
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for (size_t i = 0; i < m.rows; ++i) {
        for (size_t j = 0; j < m.cols; ++j)
            os << m.data[i][j] << "\t";
        os << "\n";
    }
    return os;
}

// Operações
Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Matrices must be the same size for summation");

    std::vector<std::vector<Rational>> result = data;
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            result[i][j] = data[i][j] + other.data[i][j];

    return Matrix(result);
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Matrices must be the same size for subtraction");

    std::vector<std::vector<Rational>> result = data;
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            result[i][j] = data[i][j] - other.data[i][j];

    return Matrix(result);
}

Matrix Matrix::operator*(const Rational& scalar) const {
    std::vector<std::vector<Rational>> result = data;
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            result[i][j] = data[i][j] * scalar;
    return Matrix(result);
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows)
        throw std::invalid_argument("Number of columns of the first matrix must be equal to the number of rows of the second");

    std::vector<std::vector<Rational>> result(rows, std::vector<Rational>(other.cols, Rational(0)));

    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < other.cols; ++j)
            for (size_t k = 0; k < cols; ++k)
                result[i][j] = result[i][j] + data[i][k] * other.data[k][j];

    return Matrix(result);
}

void Matrix::transpose() {
    // Cria uma nova estrutura com dimensões invertidas
    std::vector<std::vector<Rational>> transposed(cols, std::vector<Rational>(rows));

    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            transposed[j][i] = data[i][j];

    // Atualiza os atributos da própria matriz
    data = std::move(transposed);
    std::swap(rows, cols);
}


// =========================
// Escalonamento
// =========================

std::pair<Matrix, std::vector<Rational>>
gaussJordanSolve(const Matrix& A_input, const std::vector<Rational>& b_input)
{
    int n = static_cast<int>(A_input.numRows());
    int m = static_cast<int>(A_input.numCols());

    std::vector<std::vector<Rational>> A = A_input.getData();
    std::vector<Rational> b = b_input;

    for (int i = 0; i < n; i++) {
        // Troca de linha se pivô for zero
        if (A[i][i].num() == 0) {
            int swap_row = -1;
            for (int k = i + 1; k < n; k++) {
                if (A[k][i].num() != 0) {
                    swap_row = k;
                    break;
                }
            }
            if (swap_row != -1) {
                std::swap(A[i], A[swap_row]);
                std::swap(b[i], b[swap_row]);
            } else {
                return {Matrix(A), b};
            }
        }

        // Normaliza a linha pelo pivô
        Rational pivot = A[i][i];
        for (int j = 0; j < m; j++)
            A[i][j] = A[i][j] / pivot;
        b[i] = b[i] / pivot;
        Rational factor;

        for (int k = 0; k < n; k++) {
            if (k == i) continue;
            factor = A[k][i];
            for (int j = 0; j < m; j++)
                A[k][j] = A[k][j] - factor * A[i][j];
            b[k] = b[k] - factor * b[i];
        }
        printVector(b);
    }
    return {Matrix(A), b};
}


// =========================
// Inverter matriz
// =========================


Matrix invertMatrix(const Matrix& A_input) {
    int n = static_cast<int>(A_input.numRows());
    int m = static_cast<int>(A_input.numCols());

    if (n != m)
        throw std::invalid_argument("The matrix must be square in order to be inverted.");

    std::vector<std::vector<Rational>> A = A_input.getData();

    std::vector<std::vector<Rational>> I(n, std::vector<Rational>(n, Rational(0)));
    for (int i = 0; i < n; ++i)
        I[i][i] = Rational(1);

    for (int i = 0; i < n; ++i) {
        // Se o pivô for zero, tenta trocar a linha
        if (A[i][i].num() == 0) {
            int swap_row = -1;
            for (int k = i + 1; k < n; ++k) {
                if (A[k][i].num() != 0) {
                    swap_row = k;
                    break;
                }
            }
            if (swap_row == -1)
                throw std::runtime_error("The matrix does not have an inverse.");

            std::swap(A[i], A[swap_row]);
            std::swap(I[i], I[swap_row]);
        }

        // Normaliza a linha pelo pivô
        Rational pivot = A[i][i];
        for (int j = 0; j < n; ++j) {
            A[i][j] = A[i][j] / pivot;
            I[i][j] = I[i][j] / pivot;
        }

        // Elimina as demais entradas na coluna do pivô
        for (int k = 0; k < n; ++k) {
            if (k == i) continue;
            Rational factor = A[k][i];
            for (int j = 0; j < n; ++j) {
                A[k][j] = A[k][j] - factor * A[i][j];
                I[k][j] = I[k][j] - factor * I[i][j];
            }
        }
    }

    return Matrix(I);
}


void printVector(const std::vector<Rational>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i != v.size() - 1) std::cout << ", ";
    }
    std::cout << "]" << std::endl;
}

} // namespace mathx
