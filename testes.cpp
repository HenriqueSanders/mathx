#include "mathx.hpp"
#include <iostream>
#include <vector>

using namespace mathx;

void printMatrix(const std::vector<std::vector<Rational>>& M) {
    for (const auto& row : M) {
        for (const auto& elem : row) {
            std::cout << elem << "\t";
        }
        std::cout << "\n";
    }
}

void printVector(const std::vector<Rational>& v) {
    for (const auto& elem : v) {
        std::cout << elem << " ";
    }
    std::cout << "\n";
}

// Gauss-Jordan com matriz A e vetor b
void gaussJordanSolve(std::vector<std::vector<Rational>>& A, std::vector<Rational>& b) {
    int n = A.size();
    int tam = A[0].size();

    for (int i = 0; i < n; i++) {
        // Troca de linhas se pivô for zero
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
                std::swap(b[i], b[swap_row]); // aplicar troca também em b
            } else {
                std::cerr << "Matriz singular, não existe uma única solução.\n";
                return;
            }
        }

        // Normalizar linha pelo pivô
        Rational pivot = A[i][i];
        for (int j = 0; j < tam; j++) {
            A[i][j] = A[i][j] / pivot;
        }
        b[i] = b[i] / pivot; // ajustar b

        // Zerar coluna do pivô nas outras linhas
        for (int k = 0; k < n; k++) {
            if (k == i) continue;
            Rational factor = A[k][i];
            for (int j = 0; j < tam; j++) {
                A[k][j] = A[k][j] - factor * A[i][j];
            }
            b[k] = b[k] - factor * b[i]; // aplicar mesma operação em b

        printMatrix(A);
        std::cout << "\n";
        }
    }
}

int main() {
    set_global_precision(7);
    // Matriz A (coeficientes)
    std::vector<std::vector<Rational>> A = {
        {Rational(1), Rational(1),Rational(1)},
        {Rational(4), Rational(2),Rational(1)},
        {Rational(9), Rational(3),Rational(1)},
        {Rational(16), Rational(4),Rational(1)},
        {Rational(25), Rational(5),Rational(1)},
        {Rational(36), Rational(6),Rational(1)},
        {Rational(49), Rational(7),Rational(1)},
        {Rational(64), Rational(8),Rational(1)}
    };

    std::vector<Rational> b = {Rational(1), Rational(5),Rational(11),Rational(19),Rational(29),Rational(41),Rational(55),Rational(71)};

    std::cout << "Matriz A inicial:\n";
    printMatrix(A);
    std::cout << "\nVetor b inicial:\n";
    printVector(b);

    gaussJordanSolve(A, b);

    std::cout << "Matriz A escalonada:\n";
    printMatrix(A);

    std::cout << "\nVetor b final (soluções):\n";
    printVector(b);

    return 0;
}

