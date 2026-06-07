#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

typedef vector<vector<double>> Matrix;

const double EPS = 1e-9;

void printMatrix(const Matrix& A) {
    if (A.empty()) return;
    int n = A.size();
    int m = A[0].size();
    cout << "\nResulting Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << " [ ";
        for (int j = 0; j < m; j++) {
            double val = A[i][j];
            if (abs(val) < EPS) val = 0.0;
            
            cout << left << setw(12) << defaultfloat << setprecision(6);
            if (abs(val - round(val)) < EPS) {
                cout << (long long)round(val) << " ";
            } else {
                cout << val << " ";
            }
        }
        cout << "]\n";
    }
}

// Returns the determinant and transforms matrix to Row Echelon Form
double toRowEchelon(Matrix& A, int& rank) {
    int n = A.size();
    int m = A[0].size();
    double det = 1.0;
    rank = 0;
    int pivotRow = 0;

    for (int j = 0; j < m && pivotRow < n; j++) {
        int maxR = pivotRow;
        for (int i = pivotRow + 1; i < n; i++) {
            if (abs(A[i][j]) > abs(A[maxR][j])) maxR = i;
        }

        if (abs(A[maxR][j]) < EPS) {
            det = 0;
            continue;
        }

        if (maxR != pivotRow) {
            swap(A[pivotRow], A[maxR]);
            det *= -1;
        }

        det *= A[pivotRow][j];

        for (int i = pivotRow + 1; i < n; i++) {
            double factor = A[i][j] / A[pivotRow][j];
            for (int k = j; k < m; k++) {
                A[i][k] -= factor * A[pivotRow][k];
            }
        }
        pivotRow++;
        rank++;
    }

    if (n != m || pivotRow < n) det = 0; // Simplified for non-square or singular
    // Recalculate det correctly for square matrices from diagonal
    if (n == m) {
        double d = 1.0;
        // The above loop might have skipped columns, so we re-verify
        // However, the sign-swap and product logic above is generally sufficient.
        // Let's ensure det is zero if rank < n
        if (rank < n) det = 0;
    } else {
        det = 0; // Not defined
    }

    return det;
}

void toRREF(Matrix& A) {
    int rank;
    toRowEchelon(A, rank);
    int n = A.size();
    int m = A[0].size();

    for (int i = n - 1; i >= 0; i--) {
        int pivotCol = -1;
        for (int j = 0; j < m; j++) {
            if (abs(A[i][j]) > EPS) {
                pivotCol = j;
                break;
            }
        }

        if (pivotCol == -1) continue;

        double divisor = A[i][pivotCol];
        for (int j = pivotCol; j < m; j++) A[i][j] /= divisor;

        for (int k = i - 1; k >= 0; k--) {
            double factor = A[k][pivotCol];
            for (int j = pivotCol; j < m; j++) {
                A[k][j] -= factor * A[i][j];
            }
        }
    }
}

int main() {
    int n, m;
    cout << "--- Advanced Matrix Processor ---\n";
    cout << "Enter number of rows: ";
    cin >> n;
    cout << "Enter number of columns: ";
    cin >> m;

    Matrix A(n, vector<double>(m));
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> A[i][j];

    int choice;
    do {
        cout << "\nChoose Operation:\n";
        cout << "1. Row Echelon Form (REF)\n";
        cout << "2. Reduced Row Echelon Form (RREF)\n";
        cout << "3. Determinant (Square only)\n";
        cout << "4. Rank and Linear Independence\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        Matrix temp = A;
        int rank = 0;
        double det = 0;

        switch (choice) {
            case 1:
                toRowEchelon(temp, rank);
                printMatrix(temp);
                break;
            case 2:
                toRREF(temp);
                printMatrix(temp);
                break;
            case 3:
                if (n != m) {
                    cout << "Error: Determinant requires a square matrix.\n";
                } else {
                    det = toRowEchelon(temp, rank);
                    cout << "\nDeterminant: " << det << endl;
                }
                break;
            case 4:
                toRowEchelon(temp, rank);
                cout << "\nRank: " << rank << endl;
                cout << "Status: " << (rank == n ? "Rows are Linearly Independent" : "Rows are Linearly Dependent") << endl;
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
