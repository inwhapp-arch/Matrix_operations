#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    float a[100][100];

    // Read matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    int p = 0; // pivot row
    for (int j = 0; j < m && p < n; j++) {
        // Partial pivoting: find the row with the largest absolute value in column j
        int maxRow = p;
        for (int i = p + 1; i < n; i++) {
            if (abs(a[i][j]) > abs(a[maxRow][j]))
                maxRow = i;
        }

        // If the pivot is zero, skip this column
        if (a[maxRow][j] == 0)
            continue;

        // Swap current row with pivot row
        if (maxRow != p) {
            for (int k = 0; k < m; k++) {
                swap(a[p][k], a[maxRow][k]);
            }
        }

        // Eliminate all rows below pivot
        for (int i = p + 1; i < n; i++) {
            float dot = a[i][j] / a[p][j];
            for (int k = j; k < m; k++) {
                a[i][k] -= dot * a[p][k];
            }
        }

        p++; // move to next pivot row
    }

    // Print the resulting upper triangular matrix
    cout << fixed << setprecision(5);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
