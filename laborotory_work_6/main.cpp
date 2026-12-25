#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QVector>
#include <QString>
#include <cmath>

using namespace std;

const double PI = 3.1415926579893538;
const int MATRIX_SIZE = 8;
using Matrix = QVector<QVector<int>>;

// -------------------- Лабораторная работа № 1 --------------------

double Function1(float alpha)
{
    return pow(cos((3 / 8 * PI) - (alpha / 4)), 2)
           - pow(cos((11 / 8 * PI) + (alpha / 4)), 2);
}

double Function2(float alpha)
{
    return (sqrt(2.0) / 2.0) * sin(alpha / 2.0);
}

bool RunLab1(QTextStream &log)
{
    QFile fin("lr1_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        log << "ЛР № 1: ошибка открытия lr1_in.txt\n";
        return false;
    }

    QTextStream in(&fin);
    in.readLine();

    float alpha1 = 0.0f;
    float alpha2 = 0.0f;
    in >> alpha1 >> alpha2;
    if (in.status() != QTextStream::Ok) {
        fin.close();
        log << "ЛР № 1: ошибка чтения двух значений alpha\n";
        return false;
    }
    fin.close();

    QFile fout("lr1_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        log << "ЛР № 1: ошибка открытия lr1_out.txt для записи\n";
        return false;
    }

    QTextStream out(&fout);
    out.setRealNumberNotation(QTextStream::FixedNotation);
    out.setRealNumberPrecision(8);
    out << "Лабораторная работа № 1. Вариант 7\n";
    out << "Функция 1\nalpha = " << alpha1 << "\nz = " << Function1(alpha1) << "\n\n";
    out << "Функция 2\nalpha = " << alpha2 << "\nz2 = " << Function2(alpha2) << "\n";
    fout.close();

    log << "ЛР № 1: выполнена. Результат записан в lr1_out.txt\n";
    return true;
}

// -------------------- Лабораторная работа № 4 --------------------

bool RunLab4(QTextStream &log)
{
    QFile fin("lr4_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        log << "ЛР № 4: ошибка открытия lr4_in.txt\n";
        return false;
    }

    QTextStream in(&fin);
    in.readLine();

    int n = 0;
    double aMax = 0.0;
    in >> n >> aMax;
    if (in.status() != QTextStream::Ok || n < 5 || n > 30) {
        fin.close();
        log << "ЛР № 4: неверные входные данные (N должно быть от 5 до 30)\n";
        return false;
    }

    QVector<double> mass(n);
    for (int i = 0; i < n; ++i) {
        in >> mass[i];
        if (in.status() != QTextStream::Ok) {
            fin.close();
            log << "ЛР № 4: недостаточно элементов массива во входном файле\n";
            return false;
        }
    }
    fin.close();

    QFile fout("lr4_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        log << "ЛР № 4: ошибка открытия lr4_out.txt для записи\n";
        return false;
    }

    QTextStream out(&fout);
    out.setRealNumberNotation(QTextStream::FixedNotation);
    out.setRealNumberPrecision(3);
    out << "Лабораторная работа № 4. Вариант 7\n";
    out << "Исходный массив:\n";
    for (int i = 0; i < n; ++i)
        out << mass[i] << (i + 1 == n ? '\n' : '\t');

    // 1. Два максимальных по модулю элемента — сортировка копии массива.
    QVector<double> tmp = mass;
    for (int k = n - 1; k > 0; --k) {
        bool changed = false;
        for (int i = 0; i < k; ++i) {
            if (fabs(tmp[i]) < fabs(tmp[i + 1])) {
                double t = tmp[i];
                tmp[i] = tmp[i + 1];
                tmp[i + 1] = t;
                changed = true;
            }
        }
        if (!changed)
            break;
    }

    // 2. Сумма элементов, модуль которых меньше единицы.
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        if (fabs(mass[i]) < 1.0)
            sum += mass[i];
    }

    out << "\n1. Два максимальных по модулю элемента: "
        << tmp[0] << "; " << tmp[1] << "\n";
    out << "2. Сумма элементов с модулем меньше 1: " << sum << "\n";

    // 3. Обнуление элементов, модуль которых больше Amax.
    for (int i = 0; i < n; ++i) {
        if (fabs(mass[i]) > aMax)
            mass[i] = 0.0;
    }

    // 4. Перенос ненулевых элементов в начало с сохранением порядка.
    int j = 0;
    for (int i = 0; i < n; ++i) {
        if (fabs(mass[i]) > 0.00001) {
            mass[j] = mass[i];
            ++j;
        }
    }
    for (int i = j; i < n; ++i)
        mass[i] = 0.0;

    out << "\nКонечное состояние массива:\n";
    for (int i = 0; i < n; ++i)
        out << mass[i] << (i + 1 == n ? '\n' : '\t');

    fout.close();
    log << "ЛР № 4: выполнена. Результат записан в lr4_out.txt\n";
    return true;
}

// -------------------- Лабораторная работа № 5 --------------------

bool ReadMatrix(QTextStream &in, Matrix &a)
{
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            in >> a[i][j];
            if (in.status() != QTextStream::Ok)
                return false;
        }
    }
    return true;
}

void WriteMatrix(QTextStream &out, const Matrix &a)
{
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j)
            out << QString("%1").arg(a[i][j], 5);
        out << '\n';
    }
}

// Задание 1. Найти k, для которых k-я строка равна k-му столбцу.
QVector<int> FindMatchingRowsColumns(const Matrix &a)
{
    QVector<int> result;
    for (int k = 0; k < MATRIX_SIZE; ++k) {
        bool equal = true;
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            if (a[k][j] != a[j][k]) {
                equal = false;
                break;
            }
        }
        if (equal)
            result.push_back(k + 1); // нумерация для вывода начинается с 1
    }
    return result;
}

// Задание 2. Сумма элементов строк, содержащих хотя бы одно отрицательное число.
long long SumRowsWithNegative(const Matrix &a)
{
    long long sum = 0;
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        bool hasNegative = false;
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            if (a[i][j] < 0) {
                hasNegative = true;
                break;
            }
        }
        if (hasNegative) {
            for (int j = 0; j < MATRIX_SIZE; ++j)
                sum += a[i][j];
        }
    }
    return sum;
}

bool RunLab5(QTextStream &log)
{
    QFile fin("lr5_in.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        log << "ЛР № 5: ошибка открытия lr5_in.txt\n";
        return false;
    }

    QTextStream in(&fin);
    in.readLine();

    Matrix a(MATRIX_SIZE, QVector<int>(MATRIX_SIZE));
    if (!ReadMatrix(in, a)) {
        fin.close();
        log << "ЛР № 5: ошибка чтения матрицы 8 x 8\n";
        return false;
    }
    fin.close();

    QFile fout("lr5_out.txt");
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        log << "ЛР № 5: ошибка открытия lr5_out.txt для записи\n";
        return false;
    }

    QTextStream out(&fout);
    out << "Лабораторная работа № 5. Вариант 7\n";
    out << "Исходная матрица 8 x 8:\n";
    WriteMatrix(out, a);

    out << "\nЗадание 1. Номера k, для которых k-я строка равна k-му столбцу:\n";
    const QVector<int> indices = FindMatchingRowsColumns(a);
    if (indices.isEmpty()) {
        out << "Таких строк нет\n";
    } else {
        for (int i = 0; i < indices.size(); ++i)
            out << indices[i] << (i + 1 == indices.size() ? '\n' : ' ');
    }

    out << "\nЗадание 2. Сумма элементов всех строк, содержащих хотя бы один отрицательный элемент: ";
    out << SumRowsWithNegative(a) << '\n';

    fout.close();
    log << "ЛР № 5: выполнена. Результат записан в lr5_out.txt\n";
    return true;
}

// -------------------- Главная функция --------------------

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream log(stdout);

    log << "Лабораторная работа № 6. Вариант 7\n";
    log << "Обработка файлов для лабораторных работ № 1, 4 и 5\n\n";

    bool result1 = RunLab1(log);
    bool result4 = RunLab4(log);
    bool result5 = RunLab5(log);

    log << "\nОбработка завершена.\n";
    if (result1 && result4 && result5) {
        log << "Все три задания выполнены успешно.\n";
        return 0;
    }

    log << "Не все задания выполнены. Проверь входные файлы и сообщения об ошибках.\n";
    return 1;
}