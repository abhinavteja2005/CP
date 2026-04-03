/*
 * ==== Matrix Exponentiation ====
 * Defines a Matrix struct with multiplication
 * and a power function.
 * Solves linear recurrences quickly.
 */

// K must be a global constant (matrix dimension)
const int K = 2; 

struct Matrix {
    // Use mint from modular arithmetic template if needed
    int mat[K][K];

    Matrix() {
        memset(mat, 0, sizeof(mat));
    }

    // Identity Matrix
    static Matrix identity() {
        Matrix res;
        for (int i = 0; i < K; i++) res.mat[i][i] = 1;
        return res;
    }

    // Matrix Multiplication
    Matrix operator*(const Matrix& other) const {
        Matrix res;
        for (int i = 0; i < K; i++) {
            for (int j = 0; j < K; j++) {
                for (int l = 0; l < K; l++) {
                    // Add (mat[i][l] * other.mat[l][j]) to res.mat[i][j]
                    // Use modular arithmetic here if needed!
                    res.mat[i][j] = (res.mat[i][j] + mat[i][l] * other.mat[l][j]);
                }
            }
        }
        return res;
    }
};

// Binary Exponentiation for Matrices
Matrix power(Matrix base, int exp) {
    Matrix res = Matrix::identity();
    while (exp > 0) {
        if (exp % 2 == 1) res = res * base;
        base = base * base;
        exp /= 2;
    }
    return res;
}