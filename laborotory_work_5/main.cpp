#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <clocale>

using namespace std;

const int N = 8;
using Matrix = vector<vector<int>>;

// Заполнение матрицы случайными числами от -10 до 10
void MakeMatrix(Matrix& a) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(-10, 10);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            a[i][j] = dist(gen);
}

// Вывод матрицы
void PrintMatrix(const Matrix& a) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
}

// Поиск k, для которых k-я строка совпадает с k-м столбцом
void FindMatchingRowsColumns(const Matrix& a) {
    bool found = false;
    cout << "Номера k, для которых k-я строка совпадает с k-м столбцом:" << endl;

    for (int k = 0; k < N; k++) {
        bool equal = true;
        for (int j = 0; j < N; j++) {
            if (a[k][j] != a[j][k]) {
                equal = false;
                break;
            }
        }
        if (equal) {
            cout << k + 1 << " ";
            found = true;
        }
    }
    if (!found) cout << "Таких строк нет";
    cout << endl;
}

// Сумма всех элементов строк, содержащих хотя бы один отрицательный элемент
long long SumRowsWithNegative(const Matrix& a) {
    long long sum = 0;
    for (int i = 0; i < N; i++) {
        bool hasNegative = false;
        for (int j = 0; j < N; j++) {
            if (a[i][j] < 0) {
                hasNegative = true;
                break;
            }
        }
        if (hasNegative)
            for (int j = 0; j < N; j++)
                sum += a[i][j];
    }
    return sum;
}

int main() {
    setlocale(LC_ALL, "");
    Matrix a(N, vector<int>(N));

    cout << "Лабораторная работа № 5" << endl;
    cout << "Вариант 7. Двумерные массивы и функции" << endl;

    MakeMatrix(a);
    cout << "\nИсходная матрица 8 x 8:" << endl;
    PrintMatrix(a);

    cout << "\nЗадание 1" << endl;
    FindMatchingRowsColumns(a);

    cout << "\nЗадание 2" << endl;
    cout << "Сумма элементов строк, содержащих хотя бы один отрицательный элемент: "
         << SumRowsWithNegative(a) << endl;

    cout << "\nЛабораторная работа № 5 выполнена!" << endl;
    return 0;
}