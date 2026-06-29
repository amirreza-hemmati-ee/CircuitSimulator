#include "Solver.h"
#include <cmath>
#include <algorithm>

Vector Solver::solve(Matrix A, Vector B) {
    const int n = static_cast<int>(A.size());
    if (n == 0) return {};
    if (B.size() != static_cast<size_t>(n))
        throw std::invalid_argument("Dimension mismatch between A and B.");

    for (int k = 0; k < n; ++k) {
        int pivot = k;
        double maxVal = std::abs(A[k][k]);
        for (int i = k + 1; i < n; ++i) {
            double val = std::abs(A[i][k]);
            if (val > maxVal) { maxVal = val; pivot = i; }
        }
        if (maxVal < 1e-12) throw std::runtime_error("Singular matrix – no unique solution.");
        if (pivot != k) {
            std::swap(A[k], A[pivot]);
            std::swap(B[k], B[pivot]);
        }

        for (int i = k + 1; i < n; ++i) {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j) A[i][j] -= factor * A[k][j];
            B[i] -= factor * B[k];
        }
    }

    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double sum = B[i];
        for (int j = i + 1; j < n; ++j) sum -= A[i][j] * x[j];
        x[i] = sum / A[i][i];
    }
    return x;
}