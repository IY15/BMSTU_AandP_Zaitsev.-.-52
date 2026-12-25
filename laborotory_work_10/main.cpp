// Лабораторная работа № 10. Строки. Вариант 7
#include <iostream>
#include <clocale>
#include <limits>

// Длина C-строки без strlen.
int myStrLen(const char s[]) {
    int n = 0;
    while (s[n] != '\0') ++n;
    return n;
}

// Переворот строки в том же буфере.
void myReverse(char s[]) {
    int i = 0, j = myStrLen(s) - 1;
    while (i < j) {
        char t = s[i]; s[i] = s[j]; s[j] = t;
        ++i; --j;
    }
}

// Подсчёт слов, разделённых пробелами.
int countWords(const char s[]) {
    int i = 0, words = 0;
    while (s[i] != '\0') {
        while (s[i] == ' ' && s[i] != '\0') ++i;
        if (s[i] != '\0') ++words;
        while (s[i] != ' ' && s[i] != '\0') ++i;
    }
    return words;
}

// Поиск первого вхождения шаблона: индекс или -1.
int myStrStr(const char s[], const char t[]) {
    int n = myStrLen(s), m = myStrLen(t);
    if (m == 0) return 0;
    if (m > n) return -1;
    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && s[i + j] == t[j]) ++j;
        if (j == m) return i;
    }
    return -1;
}

// Замена непересекающихся вхождений; при нехватке места s не меняется.
bool replaceAll(char s[], const char t[], const char r[], int size) {
    if (size <= 0 || size > 256) return false;
    int n = myStrLen(s), m = myStrLen(t), q = myStrLen(r);
    if (m == 0) return true;
    char result[256];
    int i = 0, k = 0;
    while (i < n) {
        bool match = (i + m <= n);
        for (int j = 0; match && j < m; ++j)
            if (s[i + j] != t[j]) match = false;
        if (match) {
            if (k + q > size - 1) return false;
            for (int j = 0; j < q; ++j) result[k++] = r[j];
            i += m;
        } else {
            if (k >= size - 1) return false;
            result[k++] = s[i++];
        }
    }
    result[k] = '\0';
    for (int j = 0; j <= k; ++j) s[j] = result[j];
    return true;
}

// Слияние массивов, отсортированных по неубыванию.
void mergeSorted(const int a[], int n, const int b[], int m, int c[]) {
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) c[k++] = a[i++];
        else c[k++] = b[j++];
    }
    while (i < n) c[k++] = a[i++];
    while (j < m) c[k++] = b[j++];
}

// Безопасная конкатенация C-строк.
bool myConcat(char dest[], int size, const char src[]) {
    if (size <= 0 || size > 256) return false;
    int n = myStrLen(dest), m = myStrLen(src);
    if (n + m > size - 1) return false;
    for (int i = 0; i <= m; ++i) dest[n + i] = src[i];
    return true;
}

// Ввод массива с контролем размера и сортировки.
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
            std::cout << "Ошибка: массив должен быть отсортирован.\n";
            return false;
        }
    }
    return true;
}

void printArray(const int a[], int n) {
    std::cout << '[';
    for (int i = 0; i < n; ++i) {
        std::cout << a[i];
        if (i + 1 < n) std::cout << ", ";
    }
    std::cout << "]\n";
}

bool runMergeTask() {
    const int CAP = 100;
    int a[CAP], b[CAP], c[2 * CAP], n = 0, m = 0;
    if (!readArray(a, CAP, n, "A") || !readArray(b, CAP, m, "B"))
        return false;
    mergeSorted(a, n, b, m, c);
    std::cout << "Массив A: "; printArray(a, n);
    std::cout << "Массив B: "; printArray(b, m);
    std::cout << "Результат слияния: "; printArray(c, n + m);
    return true;
}

int main() {
    std::setlocale(LC_ALL, "");
    const int SZ = 256;
    int task = -1;
    std::cout << "Лабораторная работа № 10. Строки. Вариант 7\n"
              << "1 - длина, переворот и подсчёт слов\n"
              << "2 - поиск и замена подстроки\n"
              << "3 - обязательная задача: слияние массивов и конкатенация\n"
              << "4 - индивидуальное задание, вариант 7\n"
              << "0 - выполнить все задачи последовательно\n"
              << "Номер задания: ";
    if (!(std::cin >> task)) return 1;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (task == 1 || task == 0) {
        char s[SZ];
        std::cout << "Введите строку: ";
        if (!std::cin.getline(s, SZ)) return 1;
        std::cout << "Длина строки в байтах: " << myStrLen(s) << '\n'
                  << "Количество слов: " << countWords(s) << '\n';
        myReverse(s);
        std::cout << "Перевёрнутая строка: [" << s << "]\n";
    }
    if (task == 2 || task == 0) {
        char s[SZ], t[SZ], r[SZ];
        std::cout << "Исходная строка: ";
        if (!std::cin.getline(s, SZ)) return 1;
        std::cout << "Искомая подстрока: ";
        if (!std::cin.getline(t, SZ)) return 1;
        std::cout << "Строка для замены: ";
        if (!std::cin.getline(r, SZ)) return 1;
        std::cout << "Индекс первого вхождения: " << myStrStr(s, t) << '\n';
        if (replaceAll(s, t, r, SZ))
            std::cout << "Результат замены: [" << s << "]\n";
        else
            std::cout << "Недостаточно места; исходная строка сохранена: [" << s << "]\n";
    }
    if (task == 3 || task == 0) {
        std::cout << "Обязательная задача: слияние массивов\n";
        if (!runMergeTask()) return 1;
        char dest[16] = "Hello";
        const char extra[] = "1234";
        std::cout << "Строка до конкатенации: " << dest << '\n';
        if (myConcat(dest, 16, extra))
            std::cout << "После конкатенации: " << dest << '\n';
        if (!myConcat(dest, 10, "X"))
            std::cout << "Нехватка места: буфер сохранён [" << dest << "]\n";
    }
    if (task == 4 || task == 0) {
        std::cout << "Индивидуальное задание, вариант 7\n";
        if (!runMergeTask()) return 1;
    }
    if (task < 0 || task > 4) {
        std::cout << "Нет задания с таким номером.\n";
        return 1;
    }
    return 0;
}