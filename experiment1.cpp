#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace chrono;

typedef vector<vector<long long>> Matrix;

Matrix add(Matrix A, Matrix B)
{
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];

    return C;
}

Matrix subtract(Matrix A, Matrix B)
{
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];

    return C;
}

Matrix conventional(Matrix A, Matrix B)
{
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            for(int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];

    return C;
}

Matrix strassen(Matrix A, Matrix B)
{
    int n = A.size();

    if(n <= 2)
        return conventional(A, B);

    int k = n / 2;

    Matrix A11(k, vector<long long>(k));
    Matrix A12(k, vector<long long>(k));
    Matrix A21(k, vector<long long>(k));
    Matrix A22(k, vector<long long>(k));

    Matrix B11(k, vector<long long>(k));
    Matrix B12(k, vector<long long>(k));
    Matrix B21(k, vector<long long>(k));
    Matrix B22(k, vector<long long>(k));

    for(int i = 0; i < k; i++)
    {
        for(int j = 0; j < k; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+k];
            A21[i][j] = A[i+k][j];
            A22[i][j] = A[i+k][j+k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+k];
            B21[i][j] = B[i+k][j];
            B22[i][j] = B[i+k][j+k];
        }
    }

    Matrix M1 = strassen(add(A11,A22), add(B11,B22));
    Matrix M2 = strassen(add(A21,A22), B11);
    Matrix M3 = strassen(A11, subtract(B12,B22));
    Matrix M4 = strassen(A22, subtract(B21,B11));
    Matrix M5 = strassen(add(A11,A12), B22);
    Matrix M6 = strassen(subtract(A21,A11), add(B11,B12));
    Matrix M7 = strassen(subtract(A12,A22), add(B21,B22));

    Matrix C11 = add(subtract(add(M1,M4),M5),M7);
    Matrix C12 = add(M3,M5);
    Matrix C21 = add(M2,M4);
    Matrix C22 = add(add(subtract(M1,M2),M3),M6);

    Matrix C(n, vector<long long>(n, 0));

    for(int i = 0; i < k; i++)
    {
        for(int j = 0; j < k; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j+k] = C12[i][j];
            C[i+k][j] = C21[i][j];
            C[i+k][j+k] = C22[i][j];
        }
    }

    return C;
}

void display(Matrix A)
{
    for(int i = 0; i < A.size(); i++)
    {
        for(int j = 0; j < A.size(); j++)
            cout << A[i][j] << " ";

        cout << endl;
    }
}

int main()
{
    srand(time(0));

    int sizes[] = {2, 4, 8, 16, 32, 64};
    int repetitions = 5;

    cout << "Matrix Multiplication Comparison\n";

    for(int s = 0; s < 6; s++)
    {
        int n = sizes[s];

        Matrix A(n, vector<long long>(n));
        Matrix B(n, vector<long long>(n));

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
            {
                A[i][j] = rand() % 5 + 1;
                B[i][j] = rand() % 5 + 1;
            }
        }

        Matrix C1, C2;

        auto start1 = high_resolution_clock::now();

        for(int r = 0; r < repetitions; r++)
            C1 = conventional(A, B);

        auto end1 = high_resolution_clock::now();

        auto start2 = high_resolution_clock::now();

        for(int r = 0; r < repetitions; r++)
            C2 = strassen(A, B);

        auto end2 = high_resolution_clock::now();

        double time1 =
            duration_cast<microseconds>(end1-start1).count()
            / (double)repetitions;

        double time2 =
            duration_cast<microseconds>(end2-start2).count()
            / (double)repetitions;

        cout << "\nMatrix Size: " << n << " x " << n;

        cout << "\nConventional Time: "
             << time1 << " microseconds";

        cout << "\nStrassen Time: "
             << time2 << " microseconds";

        cout << "\nResults Match: "
             << (C1 == C2 ? "Yes" : "No") << endl;

        if(n <= 4)
        {
            cout << "\nResult Matrix:\n";
            display(C1);
        }
    }

    return 0;
}
