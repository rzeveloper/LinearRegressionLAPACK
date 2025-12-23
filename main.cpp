#include <iostream>
#include <vector>
#include <lapacke.h>

bool calculateLinearRegression(const double* X, const double* y, int m, int n, double* beta) {
    std::vector<double> XTX(n*n, 0.0);
    std::vector<double> XTy(n, 0.0);
    std::vector<int> ipiv(n);

    // PASO 1: Calcular X^T * X
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < m; k++) {
                XTX[i*n + j] += X[k*n + i] * X[k*n + j];
            }
        }
    }

    // PASO 2: Calcular X^T * y
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < m; k++) {
            XTy[i] += X[k*n + i] * y[k];
        }
    }

    int info = LAPACKE_dgesv(LAPACK_ROW_MAJOR, n, 1, XTX.data(), n, ipiv.data(), XTy.data(), 1);

    if (info != 0) return false;

    // Copiar resultado
    for (int i = 0; i < n; i++) {
        beta[i] = XTy[i];
    }

    return true;
}

void printResults(const double* beta, int n, const double* X, int m, const double* y) {
    std::cout << "***********************************" << std::endl;
    std::cout << "Solución Sistema:" << std::endl;
    std::cout << "***********************************" << std::endl;

    for (int i = 0; i < n; i++) {
        std::cout << "c" << (i+1) << " = " << beta[i] << std::endl;
    }
    for (int i = 0; i < m; i++) {
        double res = 0.0;
        for (int j = 0; j < n; j++) {
            res += X[i*n + j] * beta[j];
        }
        std::cout << "Ecuación " << (i+1) << ": " << res << " (debería ser " << y[i] << ")" << std::endl;
    }

    std::cout << "***********************************\n" << std::endl;
}

int main() {
    // Sistema 1:
    // 4b1 + 2b2 + 3b3 = 10
    // 3b1 + 7b2 + b3 = 19
    // 2b1 + b2 + 8b3 = 17
    int n1 = 3;
    double X1[n1*n1] = {
        4, 2, 3,
        3, 7, 1,
        2, 1, 8
    };
	double y1[n1] = {10, 19, 17};
    double beta1[3];

    if (calculateLinearRegression(X1, y1, n1, n1, beta1)) {
        printResults(beta1, n1, X1, n1, y1);
    }

    // Sistema 2
    // 4b1 + 2b2 + 3b3 = 10
    // 3b1 + 7b2 + b3 = 19
    // 2b1 + b2 + 8b3 = 17
    // 5b1 + 3b2 + 4b3 = 21
    // 1b1 + 6b2 + 2b3 = 14
    int m2 = 5;
    int n2 = 3; 
    double X2[n2 * m2] = {
        4, 2, 3,
        3, 7, 1,
        2, 1, 8,
        5, 3, 4,
        1, 6, 2
    };
    double y2[m2] = {10, 19, 17, 21, 14};
    double beta2[n2];

    if (calculateLinearRegression(X2, y2, m2, n2, beta2)) {
        printResults(beta2, n2, X2, m2, y2);
    }

    return 0;
}