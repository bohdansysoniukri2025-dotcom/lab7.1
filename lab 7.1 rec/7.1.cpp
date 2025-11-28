// Lab_7_1.cpp

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void CreateRow(int** a, const int rowNo, const int colCount, const int Low, const int High);
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);

void PrintRow(int** a, const int rowNo, const int colCount);
void Print(int** a, const int rowCount, const int colCount);

void Sort(int** a, const int rowCount, const int colCount, int i0 = 0, int i1 = 0);
void Change(int** a, const int row1, const int row2, const int colCount);

void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);

int main()
{
    srand((unsigned)time(NULL));

    const int Low = 5;
    const int High = 67;
    const int rowCount = 9;
    const int colCount = 5;

    int** a = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);

    Sort(a, rowCount, colCount);
    Print(a, rowCount, colCount);

    int S = 0, k = 0;
    Calc(a, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(a, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// рекурсивне формування

void CreateRow(int** a, const int rowNo, const int colCount, const int Low, const int High)
{
    if (colCount == 0)
        return;
    a[rowNo][colCount - 1] = Low + rand() % (High - Low + 1);
    CreateRow(a, rowNo, colCount - 1, Low, High);
}

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    if (rowCount == 0)
        return;
    CreateRow(a, rowCount - 1, colCount, Low, High);
    Create(a, rowCount - 1, colCount, Low, High);
}

// рекурсивне виведення 

void PrintRow(int** a, const int rowNo, const int colCount)
{
    if (colCount == 0)
        return;
    PrintRow(a, rowNo, colCount - 1);
    cout << setw(4) << a[rowNo][colCount - 1];
}

void Print(int** a, const int rowCount, const int colCount)
{
    if (rowCount == 0)
        return;
    Print(a, rowCount - 1, colCount);
    PrintRow(a, rowCount - 1, colCount);
    cout << endl;
}

// рекурсивне сортування 
// ↓ ↓ | ↓
void Sort(int** a, const int rowCount, const int colCount, int i0, int i1)
{
    if (i0 == rowCount - 1)
        return;
    if (i1 == rowCount - i0 - 1)
    {
        Sort(a, rowCount, colCount, i0 + 1, 0);
        return;
    }

    if ((a[i1][0] < a[i1 + 1][0]) ||
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) ||
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] &&
         a[i1][3] < a[i1 + 1][3]))
    {
        Change(a, i1, i1 + 1, colCount);
    }

    Sort(a, rowCount, colCount, i0, i1 + 1);
}

void Change(int** a, const int row1, const int row2, const int colCount)
{
    if (colCount == 0)
        return;
    int tmp = a[row1][colCount - 1];
    a[row1][colCount - 1] = a[row2][colCount - 1];
    a[row2][colCount - 1] = tmp;
    Change(a, row1, row2, colCount - 1);
}

// ---------- РЕКУРСИВНИЙ ПОШУК + ЗАМІНА ----------
// Критерій: всі, крім парних або кратних 13
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i, int j)
{
    if (i == rowCount)
        return;
    if (j == colCount)
    {
        Calc(a, rowCount, colCount, S, k, i + 1, 0);
        return;
    }

    if (!(a[i][j] % 2 == 0 || a[i][j] % 13 == 0))
    {
        S += a[i][j];
        k++;
        a[i][j] = 0;
    }

    Calc(a, rowCount, colCount, S, k, i, j + 1);
}