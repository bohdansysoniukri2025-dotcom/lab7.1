// Lab_7_1.cpp
// Варіант 24.

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);
void Sort(int** a, const int rowCount, const int colCount);
void Change(int** a, const int row1, const int row2, const int colCount);
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = 5;    
    int High = 67;

    int rowCount = 9;
    int colCount = 5;

    int** a = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // Формування та виведення матриці
    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);

    // Впорядкування рядків матриці за ключами
    Sort(a, rowCount, colCount);
    Print(a, rowCount, colCount);

    int S = 0; 
    int k = 0; 
    Calc(a, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(a, rowCount, colCount);

    // Видалення пам‘яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// Функція створення матриці випадковими числами
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Форматоване виведення матриці
void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Сортування рядків матриці за ключами: ↓ ↓ | ↓
void Sort(int** a, const int rowCount, const int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
            if ( (a[i1][0] < a[i1 + 1][0]) ||                                      // 1-й стовпчик ↓
                 (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) ||        // 2-й стовпчик ↓
                 (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] &&
                  a[i1][3] < a[i1 + 1][3]) )                                      // 4-й стовпчик ↓
                Change(a, i1, i1 + 1, colCount);
}

// Обмін двох рядків матриці
void Change(int** a, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}

void Calc(int** a, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            if (!(a[i][j] % 2 == 0 || a[i][j] % 13 == 0))  
            {
                S += a[i][j];
                k++;
                a[i][j] = 0; 
            }
}
