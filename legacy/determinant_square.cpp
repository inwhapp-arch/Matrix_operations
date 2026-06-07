#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double a[100][100];
    double det = 1;
    double dot = 0;
    const double eps = 1e-9;
    int n, m, p = 0;

    cin >> n >> m;

    if(n != m) {
        cout << "Determinantul exista doar pentru matrice patratica!" << endl;
        return 0;
    }

    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> a[i][j];

    for(int j = 0; j < m; j++)
    {
        // Găsim pivotul nenul pentru coloana j
        int pivotRow = -1;
        for(int i = p; i < n; i++)
        {
            if(fabs(a[i][j]) > eps)
            {
                pivotRow = i;
                break;
            }
        }

        if(pivotRow == -1) 
        {
            // Coloana complet zero: determinant = 0
            det = 0;
            continue;
        }

        if(pivotRow != p)
        {
            // Schimbăm rândurile și inversăm semnul determinantului
            for(int k = 0; k < m; k++)
                swap(a[p][k], a[pivotRow][k]);
            det *= -1;
        }

        // Eliminăm elementele de sub pivot
        for(int i = p + 1; i < n; i++)
        {
            if(fabs(a[i][j]) > eps)
            {
                dot = a[i][j] / a[p][j];
                for(int k = j; k < m; k++)
                    a[i][k] -= dot * a[p][k];
            }
        }

        p++;
    }

    // Calculăm determinantul ca produsul diagonalelor
    for(int i = 0; i < n; i++)
        det *= a[i][i];

    // Afișăm matricea triunghiulară superioară
    cout << "Matrice triunghiulara superioara:" << endl;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
            cout << " ( " << a[i][j] << " ) ";
        cout << endl;
    }

    cout << "\nDeterminant: " << det << endl;

    return 0;
}
