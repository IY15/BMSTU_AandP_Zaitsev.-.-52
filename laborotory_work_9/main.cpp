// Лабораторная работа № 9. Структуры и объединения. Вариант 7
// C++17
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <cstddef>
#include <limits>
#include <clocale>
#include <algorithm>

using namespace std;

// ---------------- Задача 1. Студенты ----------------
struct Student {
    string surname, name;
    int group = 0;
    int marks[3] = {0, 0, 0};
};

// Ввод студента с проверкой группы и оценок.
bool inputStudent(Student& s) {
    cout << "Фамилия: ";
    if (!(cin >> s.surname) || s.surname.empty()) return false;
    cout << "Имя: ";
    if (!(cin >> s.name) || s.name.empty()) return false;
    cout << "Номер группы (положительное число): ";
    if (!(cin >> s.group) || s.group <= 0) {
        cout << "Ошибка: номер группы должен быть положительным.\n";
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        cout << "Оценка " << i + 1 << " (1..5): ";
        if (!(cin >> s.marks[i]) || s.marks[i] < 1 || s.marks[i] > 5) {
            cout << "Ошибка: оценка должна быть от 1 до 5.\n";
            return false;
        }
    }
    return true;
}

// Вычисление среднего балла.
double averageMark(const Student& s) {
    return (s.marks[0] + s.marks[1] + s.marks[2]) / 3.0;
}

// Вывод одной записи о студенте.
void printStudent(const Student& s) {
    cout << left << setw(15) << s.surname << setw(13) << s.name
         << setw(9) << s.group << s.marks[0] << ' ' << s.marks[1]
         << ' ' << s.marks[2] << "  " << fixed << setprecision(2)
         << averageMark(s) << '\n';
}

// Поиск индекса студента с максимальным средним баллом.
size_t findBestStudent(const vector<Student>& a) {
    size_t best = 0;
    for (size_t i = 1; i < a.size(); ++i)
        if (averageMark(a[i]) > averageMark(a[best])) best = i;
    return best;
}

// Выполнение обязательной задачи 1.
void studentTask() {
    int n = 0;
    cout << "\nКоличество студентов (5..100): ";
    if (!(cin >> n) || n < 5 || n > 100) {
        cout << "Некорректное количество студентов.\n";
        return;
    }
    vector<Student> students(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) {
        cout << "\nСтудент " << i + 1 << ":\n";
        if (!inputStudent(students[static_cast<size_t>(i)])) {
            cout << "Ввод прерван из-за некорректных данных.\n";
            return;
        }
    }
    cout << "\nФамилия        Имя          Группа   Оценки  Средний балл\n";
    for (const Student& s : students) printStudent(s);
    cout << "\nЛучший студент:\n";
    printStudent(students[findBestStudent(students)]);
}

// ---------------- Задача 2. Раскладка в памяти ----------------
struct LayoutA { char c; int i; double d; short s; };
struct LayoutB { double d; int i; short s; char c; };
struct LayoutC { short s; char c; double d; int i; };
struct OptimizedLayout { double d; int i; short s; char c; };
#pragma pack(push, 1)
struct PackedLayout { char c; int i; double d; short s; };
#pragma pack(pop)

// Печать размера, выравнивания и смещений полей.
template<class T>
void layoutRow(const string& name, size_t c, size_t i, size_t d, size_t s) {
    cout << left << setw(18) << name << setw(9) << sizeof(T)
    << setw(9) << alignof(T) << setw(8) << c << setw(8) << i
    << setw(8) << d << setw(8) << s << '\n';
}

// Выполнение обязательной задачи 2.
void memoryTask() {
    cout << "\nТипы: sizeof / alignof\n"
         << "char: " << sizeof(char) << " / " << alignof(char) << '\n'
         << "short: " << sizeof(short) << " / " << alignof(short) << '\n'
         << "int: " << sizeof(int) << " / " << alignof(int) << '\n'
         << "double: " << sizeof(double) << " / " << alignof(double) << '\n';
    cout << "\nСтруктура         sizeof   alignof  char    int     double  short\n";
    layoutRow<LayoutA>("LayoutA", offsetof(LayoutA,c), offsetof(LayoutA,i),
                       offsetof(LayoutA,d), offsetof(LayoutA,s));
    layoutRow<LayoutB>("LayoutB", offsetof(LayoutB,c), offsetof(LayoutB,i),
                       offsetof(LayoutB,d), offsetof(LayoutB,s));
    layoutRow<LayoutC>("LayoutC", offsetof(LayoutC,c), offsetof(LayoutC,i),
                       offsetof(LayoutC,d), offsetof(LayoutC,s));
    layoutRow<OptimizedLayout>("Optimized", offsetof(OptimizedLayout,c),
                               offsetof(OptimizedLayout,i), offsetof(OptimizedLayout,d),
                               offsetof(OptimizedLayout,s));
    layoutRow<PackedLayout>("Packed", offsetof(PackedLayout,c),
                            offsetof(PackedLayout,i), offsetof(PackedLayout,d),
                            offsetof(PackedLayout,s));
    struct OneChar { char x; };
    struct Empty {};
    cout << "\nOneChar: sizeof=" << sizeof(OneChar)
         << ", alignof=" << alignof(OneChar)
         << "; Empty: sizeof=" << sizeof(Empty) << '\n';
    LayoutA arr[2]{};
    auto delta = reinterpret_cast<const char*>(&arr[1]) -
                 reinterpret_cast<const char*>(&arr[0]);
    cout << "Расстояние между элементами массива LayoutA: " << delta
         << " байт; sizeof(LayoutA)=" << sizeof(LayoutA) << '\n';
    cout << "Экономия Optimized относительно LayoutA: "
         << static_cast<long long>(sizeof(LayoutA)) -
                static_cast<long long>(sizeof(OptimizedLayout)) << " байт.\n";
}

// ---------------- Задача 3. Tagged union ----------------
enum class SensorTag { NONE, INT, FLOAT, TEXT };

struct SensorValue {
    SensorTag tag = SensorTag::NONE;
    union {
        long long integerValue;
        double floatValue;
        char textValue[32];
    };
};

// Запись целого значения и установка тега.
void putInt(SensorValue& v, long long x) {
    v.tag = SensorTag::INT;
    v.integerValue = x;
}

// Запись вещественного значения и установка тега.
void putFloat(SensorValue& v, double x) {
    v.tag = SensorTag::FLOAT;
    v.floatValue = x;
}

// Запись текста с ограничением буфера.
void putText(SensorValue& v, const string& x) {
    v.tag = SensorTag::TEXT;
    size_t n = min(x.size(), sizeof(v.textValue) - 1);
    for (size_t i = 0; i < n; ++i) v.textValue[i] = x[i];
    v.textValue[n] = '\0';
}

// Чтение целого только при активном теге INT.
bool readInt(const SensorValue& v, long long& x) {
    if (v.tag != SensorTag::INT) return false;
    x = v.integerValue;
    return true;
}

// Чтение вещественного только при активном теге FLOAT.
bool readFloat(const SensorValue& v, double& x) {
    if (v.tag != SensorTag::FLOAT) return false;
    x = v.floatValue;
    return true;
}

// Чтение текста только при активном теге TEXT.
bool readText(const SensorValue& v, string& x) {
    if (v.tag != SensorTag::TEXT) return false;
    x = v.textValue;
    return true;
}

// Вывод активного значения в соответствии с тегом.
void printSensor(const SensorValue& v) {
    switch (v.tag) {
    case SensorTag::NONE: cout << "(пусто)"; break;
    case SensorTag::INT: cout << v.integerValue; break;
    case SensorTag::FLOAT: cout << v.floatValue; break;
    case SensorTag::TEXT: cout << v.textValue; break;
    }
}

// Демонстрация всех вариантов union и защиты неправильного чтения.
void unionTask() {
    SensorValue v{};
    cout << "\nsizeof(SensorValue)=" << sizeof(SensorValue)
         << ", alignof=" << alignof(SensorValue) << '\n';
    cout << "Начальное значение: "; printSensor(v); cout << '\n';
    putInt(v, 42);
    cout << "После putInt: "; printSensor(v); cout << '\n';
    long long i = 0;
    double d = 0;
    string s;
    if (readInt(v, i)) cout << "readInt: OK, " << i << '\n';
    if (!readFloat(v, d)) cout << "readFloat: ошибка — тег не FLOAT.\n";
    putFloat(v, 3.14);
    cout << "После putFloat: "; printSensor(v); cout << '\n';
    if (readFloat(v, d)) cout << "readFloat: OK, " << d << '\n';
    putText(v, "temperature=25C");
    cout << "После putText: "; printSensor(v); cout << '\n';
    if (readText(v, s)) cout << "readText: OK, " << s << '\n';
    if (!readInt(v, i)) cout << "readInt: ошибка — тег не INT.\n";
    putText(v, string(40, 'X'));
    cout << "Длинный текст (не более 31 символа): "; printSensor(v); cout << '\n';
}

// ---------------- Вариант 7. Вектор Vec3 ----------------
struct Vec3 { double x = 0, y = 0, z = 0; };

// Сложение векторов.
Vec3 add(const Vec3& a, const Vec3& b) {
    return {a.x+b.x, a.y+b.y, a.z+b.z};
}

// Вычитание векторов.
Vec3 subtract(const Vec3& a, const Vec3& b) {
    return {a.x-b.x, a.y-b.y, a.z-b.z};
}

// Скалярное произведение.
double dotProduct(const Vec3& a, const Vec3& b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

// Векторное произведение.
Vec3 crossProduct(const Vec3& a, const Vec3& b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}

// Евклидова длина вектора.
double vectorLength(const Vec3& a) {
    return sqrt(dotProduct(a, a));
}

// Нормализация; для нулевого вектора возвращает false.
bool normalize(const Vec3& a, Vec3& result) {
    double len = vectorLength(a);
    if (len <= numeric_limits<double>::epsilon()) return false;
    result = {a.x/len, a.y/len, a.z/len};
    return true;
}

// Вывод вектора.
void printVec(const string& label, const Vec3& v) {
    cout << label << '(' << v.x << ", " << v.y << ", " << v.z << ")\n";
}

// Ввод координат вектора.
bool inputVec(const string& name, Vec3& v) {
    cout << "Введите координаты " << name << " (x y z): ";
    return static_cast<bool>(cin >> v.x >> v.y >> v.z);
}

// Выполнение индивидуального задания варианта 7.
void vectorTask() {
    Vec3 a, b, na, nb;
    cout << "\nВариант 7 — операции с векторами Vec3.\n";
    if (!inputVec("A", a) || !inputVec("B", b)) {
        cout << "Ошибка ввода координат.\n";
        return;
    }
    cout << fixed << setprecision(4);
    printVec("A = ", a);
    printVec("B = ", b);
    printVec("A + B = ", add(a,b));
    printVec("A - B = ", subtract(a,b));
    cout << "A · B = " << dotProduct(a,b) << '\n';
    printVec("A x B = ", crossProduct(a,b));
    cout << "|A| = " << vectorLength(a) << '\n';
    cout << "|B| = " << vectorLength(b) << '\n';
    if (normalize(a, na)) {
        printVec("Нормализованный A = ", na);
        cout << "Длина нормализованного A = " << vectorLength(na) << '\n';
    } else cout << "A — нулевой вектор; нормализация не определена.\n";
    if (normalize(b, nb)) {
        printVec("Нормализованный B = ", nb);
        cout << "Длина нормализованного B = " << vectorLength(nb) << '\n';
    } else cout << "B — нулевой вектор; нормализация не определена.\n";
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    cout << "Лабораторная работа № 9. Вариант 7\n"
         << "1 — Студенты\n2 — Память структур\n3 — Tagged union\n"
         << "4 — Векторы Vec3 (вариант 7)\n0 — Все задачи\nВыбор: ";
    int choice = -1;
    if (!(cin >> choice)) {
        cout << "Ошибка ввода меню.\n";
        return 1;
    }
    switch (choice) {
    case 0: studentTask(); memoryTask(); unionTask(); vectorTask(); break;
    case 1: studentTask(); break;
    case 2: memoryTask(); break;
    case 3: unionTask(); break;
    case 4: vectorTask(); break;
    default: cout << "Неизвестный пункт меню.\n"; return 1;
    }
    return 0;
}