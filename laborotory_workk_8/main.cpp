// Лабораторная работа № 8. Строки. Вариант 7
// Обязательные задания и слияние двух отсортированных массивов.

#include <iostream>
#include <clocale>
#include <limits>

// Определение длины строки без strlen.
int myStrLen(const char s[]) {
    int length = 0;
    while (s[length] != '\0') {
        ++length;
    }
    return length;
}

// Переворот строки в том же массиве.
void myReverse(char s[]) {
    int left = 0;
    int right = myStrLen(s) - 1;

    while (left < right) {
        char temp = s[left];
        s[left] = s[right];
        s[right] = temp;
        ++left;
        --right;
    }
}

// Подсчёт слов. Слово — последовательность символов, отличных от пробела.
int countWords(const char s[]) {
    int words = 0;
    int i = 0;

    while (s[i] != '\0') {
        while (s[i] == ' ' && s[i] != '\0') {
            ++i;
        }

        if (s[i] != '\0') {
            ++words;
        }

        while (s[i] != ' ' && s[i] != '\0') {
            ++i;
        }
    }

    return words;
}

// Поиск первого вхождения шаблона. Возвращает индекс или -1.
int myStrStr(const char s[], const char t[]) {
    const int n = myStrLen(s);
    const int m = myStrLen(t);

    if (m == 0) {
        return 0;
    }

    if (m > n) {
        return -1;
    }

    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && s[i + j] == t[j]) {
            ++j;
        }
        if (j == m) {
            return i;
        }
    }

    return -1;
}

// Замена всех непересекающихся вхождений t на r.
// При нехватке места исходная строка остаётся без изменений.
bool replaceAll(char s[], const char t[], const char r[], int size) {
    if (size <= 0 || size > 256) {
        return false;
    }

    const int sourceLength = myStrLen(s);
    const int patternLength = myStrLen(t);
    const int replacementLength = myStrLen(r);

    if (patternLength == 0) {
        return true;
    }

    char result[256];
    int i = 0;
    int k = 0;

    while (i < sourceLength) {
        bool match = true;

        if (i + patternLength > sourceLength) {
            match = false;
        } else {
            for (int j = 0; j < patternLength; ++j) {
                if (s[i + j] != t[j]) {
                    match = false;
                    break;
                }
            }
        }

        if (match) {
            if (k + replacementLength > size - 1) {
                return false;
            }
            for (int j = 0; j < replacementLength; ++j) {
                result[k++] = r[j];
            }
            i += patternLength;
        } else {
            if (k >= size - 1) {
                return false;
            }
            result[k++] = s[i++];
        }
    }

    result[k] = '\0';

    for (int j = 0; j <= k; ++j) {
        s[j] = result[j];
    }

    return true;
}

// Слияние двух массивов, отсортированных по неубыванию.
void mergeSorted(const int a[], int n, const int b[], int m, int c[]) {
    int i = 0;
    int j = 0;
    int k = 0;

    while (i < n && j < m) {
        if (a[i] <= b[j]) {
            c[k++] = a[i++];
        } else {
            c[k++] = b[j++];
        }
    }

    while (i < n) {
        c[k++] = a[i++];
    }

    while (j < m) {
        c[k++] = b[j++];
    }
}

// Безопасная конкатенация строк.
bool myConcat(char dest[], int size, const char src[]) {
    if (size <= 0) {
        return false;
    }

    const int destLength = myStrLen(dest);
    const int srcLength = myStrLen(src);

    if (destLength + srcLength > size - 1) {
        return false;
    }

    for (int i = 0; i <= srcLength; ++i) {
        dest[destLength + i] = src[i];
    }

    return true;
}

// Ввод массива целых чисел с проверкой размера.
bool readArray(int a[], int capacity, int& n, const char name[]) {
    std::cout << "Количество элементов массива " << name
              << " (0.." << capacity << "): ";

    if (!(std::cin >> n) || n < 0 || n > capacity) {
        std::cout << "Некорректный размер массива.\n";
        return false;
    }

    std::cout << "Введите " << n << " элементов по неубыванию: ";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> a[i])) {
            std::cout << "Ошибка ввода элемента.\n";
            return false;
        }
        if (i > 0 && a[i] < a[i - 1]) {
            std::cout << "Ошибка: массив должен быть отсортирован "
                         "по неубыванию.\n";
            return false;
        }
    }

    return true;
}

// Вывод массива.
void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << a[i];
        if (i + 1 < n) {
            std::cout << ' ';
        }
    }
    std::cout << '\n';
}

int main() {
    std::setlocale(LC_ALL, "");

    const int STRING_SIZE = 256;
    const int ARRAY_SIZE = 100;

    int task = 0;

    std::cout << "Лабораторная работа № 8. Вариант 7\n";
    std::cout << "1 - длина, переворот и подсчёт слов\n";
    std::cout << "2 - поиск и замена подстроки\n";
    std::cout << "3 - обязательная задача: слияние массивов и конкатенация\n";
    std::cout << "4 - индивидуальное задание, вариант 7\n";
    std::cout << "Номер задания: ";

    if (!(std::cin >> task)) {
        return 0;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (task == 1) {
        char s[STRING_SIZE];

        std::cout << "Введите строку: ";
        if (!std::cin.getline(s, STRING_SIZE)) {
            std::cout << "Ошибка ввода строки.\n";
            return 0;
        }

        std::cout << "Длина строки: " << myStrLen(s) << '\n';
        std::cout << "Количество слов: " << countWords(s) << '\n';

        myReverse(s);
        std::cout << "Перевёрнутая строка: [" << s << "]\n";
    } else if (task == 2) {
        char s[STRING_SIZE];
        char pattern[STRING_SIZE];
        char replacement[STRING_SIZE];

        std::cout << "Исходная строка: ";
        if (!std::cin.getline(s, STRING_SIZE)) {
            std::cout << "Ошибка ввода строки.\n";
            return 0;
        }

        std::cout << "Искомая подстрока: ";
        if (!std::cin.getline(pattern, STRING_SIZE)) {
            std::cout << "Ошибка ввода шаблона.\n";
            return 0;
        }

        std::cout << "Строка для замены: ";
        if (!std::cin.getline(replacement, STRING_SIZE)) {
            std::cout << "Ошибка ввода замены.\n";
            return 0;
        }

        std::cout << "Индекс первого вхождения: "
                  << myStrStr(s, pattern) << '\n';

        if (replaceAll(s, pattern, replacement, STRING_SIZE)) {
            std::cout << "Результат замены: [" << s << "]\n";
        } else {
            std::cout << "Недостаточно места. Исходная строка не изменена: ["
                      << s << "]\n";
        }
    } else if (task == 3 || task == 4) {
        int a[ARRAY_SIZE];
        int b[ARRAY_SIZE];
        int c[ARRAY_SIZE * 2];
        int n = 0;
        int m = 0;

        std::cout << (task == 3
                          ? "Обязательная задача — слияние массивов.\n"
                          : "Индивидуальное задание, вариант 7.\n");

        if (!readArray(a, ARRAY_SIZE, n, "A")) {
            return 0;
        }
        if (!readArray(b, ARRAY_SIZE, m, "B")) {
            return 0;
        }

        mergeSorted(a, n, b, m, c);

        std::cout << "Массив A: ";
        printArray(a, n);
        std::cout << "Массив B: ";
        printArray(b, m);
        std::cout << "Результат слияния: ";
        printArray(c, n + m);

        if (task == 3) {
            char dest[16] = "Hello";
            const char src[] = "1234";

            std::cout << "Строка до конкатенации: " << dest << '\n';
            if (myConcat(dest, 16, src)) {
                std::cout << "После конкатенации: " << dest << '\n';
            }

            if (!myConcat(dest, 10, "X")) {
                std::cout << "Проверка переполнения: места недостаточно; "
                             "строка осталась [" << dest << "].\n";
            }
        }
    } else {
        std::cout << "Нет задания с таким номером.\n";
    }

    return 0;
}