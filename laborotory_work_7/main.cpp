#include <iostream>
#include <vector>
#include <clocale>

using namespace std;

// Рекурсивный ввод массива без циклов.
void readArray(vector<int>& arr, int index)
{
    if (index == static_cast<int>(arr.size())) {
        return;
    }
    cin >> arr[index];
    readArray(arr, index + 1);
}

// Рекурсивный вывод массива без циклов.
void printArray(const vector<int>& arr, int index)
{
    if (index == static_cast<int>(arr.size())) {
        cout << '\n';
        return;
    }
    cout << arr[index] << ' ';
    printArray(arr, index + 1);
}

// Проверка упорядоченности по неубыванию: равные элементы допускаются.
bool isSortedAscending(const vector<int>& arr, int index)
{
    if (index >= static_cast<int>(arr.size()) - 1) {
        return true;
    }
    if (arr[index] > arr[index + 1]) {
        return false;
    }
    return isSortedAscending(arr, index + 1);
}

// Рекурсивный двоичный поиск первого вхождения target.
int binarySearchFirst(const vector<int>& arr, int target,
                      int left, int right)
{
    if (left > right) {
        return -1;
    }

    const int middle = left + (right - left) / 2;

    if (arr[middle] == target) {
        const int earlier = binarySearchFirst(
            arr, target, left, middle - 1
            );
        return (earlier != -1) ? earlier : middle;
    }

    if (arr[middle] < target) {
        return binarySearchFirst(
            arr, target, middle + 1, right
            );
    }

    return binarySearchFirst(
        arr, target, left, middle - 1
        );
}

int main()
{
    setlocale(LC_ALL, "");
    int n = 0;

    cout << "Лабораторная работа № 7. Вариант 7\n";
    cout << "Введите количество элементов массива (1..1000): ";

    if (!(cin >> n) || n < 1 || n > 1000) {
        cout << "Ошибка: размер массива должен быть от 1 до 1000.\n";
        return 1;
    }

    vector<int> arr(n);
    cout << "Введите " << n << " целых элементов массива:\n";
    readArray(arr, 0);

    if (!cin) {
        cout << "Ошибка: некорректные данные массива.\n";
        return 1;
    }

    cout << "Исходный массив: ";
    printArray(arr, 0);

    if (!isSortedAscending(arr, 0)) {
        cout << "Массив не упорядочен по возрастанию.\n";
        cout << "Двоичный поиск не выполняется: массив должен быть отсортирован.\n";
        return 0;
    }

    cout << "Массив упорядочен по возрастанию.\n";

    int target = 0;
    cout << "Введите искомый элемент: ";
    if (!(cin >> target)) {
        cout << "Ошибка: искомое значение должно быть целым числом.\n";
        return 1;
    }

    const int index = binarySearchFirst(
        arr, target, 0, static_cast<int>(arr.size()) - 1
        );

    if (index == -1) {
        cout << "Элемент " << target << " не найден.\n";
    } else {
        cout << "Элемент " << target
             << " найден. Индекс первого вхождения: "
             << index << ".\n";
    }
    return 0;
}