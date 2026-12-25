#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {

    int N;
    int arr[30];
    int temp[30];

    cout << "Лабораторная работа №4" << endl;
    cout << "Вариант 7" << endl;
    cout << "Одномерные массивы" << endl;

    // Ввод количества элементов
    cout << "\nВведите количество N (от 5 до 30): ";
    cin >> N;

    if (N > 30) {
        cout << "N больше 30. Присвоено значение 30." << endl;
        N = 30;
    }
    else if (N < 5) {
        cout << "N меньше 5. Присвоено значение 5." << endl;
        N = 5;
    }

    // Генератор случайных чисел
    srand(time(0));

    // Формирование массива
    cout << "\nИсходный массив:" << endl;

    for (int i = 0; i < N; i++) {
        arr[i] = -5 + rand() % 11;
        cout << setw(5) << arr[i];
    }

    cout << endl;

    // =====================================
    // ЗАДАНИЕ 1
    // Номер максимального элемента массива
    // =====================================

    int max = arr[0];
    int maxIndex = 0;

    for (int i = 1; i < N; i++) {

        if (arr[i] > max) {
            max = arr[i];
            maxIndex = i;
        }
    }

    cout << "\nЗадание 1" << endl;

    cout << "Максимальный элемент: " << max << endl;
    cout << "Номер максимального элемента: "
         << maxIndex + 1 << endl;


    // =====================================
    // ЗАДАНИЕ 2
    // Произведение элементов между
    // первым и вторым нулевыми элементами
    // =====================================

    int firstZero = -1;
    int secondZero = -1;

    for (int i = 0; i < N; i++) {

        if (arr[i] == 0) {

            if (firstZero == -1) {
                firstZero = i;
            }
            else {
                secondZero = i;
                break;
            }
        }
    }

    cout << "\nЗадание 2" << endl;

    if (firstZero != -1 && secondZero != -1) {

        long double product = 1;

        for (int i = firstZero + 1; i < secondZero; i++) {
            product *= arr[i];
        }

        cout << "Первый ноль находится на позиции: "
             << firstZero + 1 << endl;

        cout << "Второй ноль находится на позиции: "
             << secondZero + 1 << endl;

        cout << "Произведение элементов между нулями: "
             << setprecision(15) << product << endl;
    }
    else {
        cout << "В массиве недостаточно двух нулевых элементов." << endl;
    }


    // =====================================
    // ЗАДАНИЕ 3
    // Нечетные позиции в первую половину,
    // четные позиции во вторую половину
    // =====================================

    cout << "\nЗадание 3" << endl;

    int j = 0;

    // Сначала элементы с нечетных позиций
    for (int i = 0; i < N; i++) {

        if (i % 2 == 0) {
            temp[j] = arr[i];
            j++;
        }
    }

    // Затем элементы с четных позиций
    for (int i = 0; i < N; i++) {

        if (i % 2 != 0) {
            temp[j] = arr[i];
            j++;
        }
    }

    // Перенос результата обратно в массив
    for (int i = 0; i < N; i++) {
        arr[i] = temp[i];
    }

    cout << "Преобразованный массив:" << endl;

    for (int i = 0; i < N; i++) {
        cout << setw(5) << arr[i];
    }

    cout << endl;

    cout << "\nЛабораторная работа №4 выполнена!" << endl;

    return 0;
}