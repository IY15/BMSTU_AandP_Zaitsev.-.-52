// Лабораторная работа № 11. Односвязный список. Вариант 7. C++17.
#include <iostream>
#include <limits>
#include <chrono>
#include <random>
#include <vector>
#include <clocale>

struct Node { int data; Node* next; };
static long long createdNodes = 0, deletedNodes = 0;

Node* createNode(int value, Node* next = nullptr) {
    Node* p = new Node{value, next}; ++createdNodes; return p;
}
Node* pushFront(Node* head, int value) { return createNode(value, head); }
Node* pushBack(Node* head, int value) {
    Node* p = createNode(value);
    if (!head) return p;
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = p; return head;
}
bool insertAt(Node*& head, int pos, int value) {
    if (pos < 0) return false;
    if (pos == 0) { head = pushFront(head, value); return true; }
    Node* prev = head;
    for (int i = 0; prev && i < pos - 1; ++i) prev = prev->next;
    if (!prev) return false;
    prev->next = createNode(value, prev->next); return true;
}
Node* findByValue(Node* head, int value) {
    for (Node* p = head; p; p = p->next) if (p->data == value) return p;
    return nullptr;
}
bool removeByValue(Node*& head, int value) {
    if (!head) return false;
    if (head->data == value) {
        Node* victim = head; head = head->next;
        delete victim; ++deletedNodes; return true;
    }
    Node* prev = head;
    while (prev->next && prev->next->data != value) prev = prev->next;
    if (!prev->next) return false;
    Node* victim = prev->next;
    prev->next = victim->next; delete victim; ++deletedNodes; return true;
}
void printList(const Node* head) {
    if (!head) std::cout << "(пусто)";
    for (auto p = head; p; p = p->next) {
        std::cout << p->data;
        if (p->next) std::cout << " -> ";
    }
    std::cout << '\n';
}
int listLength(const Node* head) {
    int n = 0; for (auto p = head; p; p = p->next) ++n; return n;
}
void clearList(Node*& head) {
    while (head) {
        Node* next = head->next; delete head; ++deletedNodes; head = next;
    }
}
void removeDuplicates(Node* head) {
    for (Node* cur = head; cur; cur = cur->next) {
        Node* prev = cur; Node* p = cur->next;
        while (p) {
            if (p->data == cur->data) {
                Node* victim = p; prev->next = p->next; p = p->next;
                delete victim; ++deletedNodes;
            } else { prev = p; p = p->next; }
        }
    }
}
// Вариант 7: slow проходит один узел, fast — два.
// При чётной длине возвращается второй центральный элемент.
Node* findMiddle(Node* head) {
    if (!head) return nullptr;
    Node* slow = head; Node* fast = head;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}
void demoBasic() {
    Node* h = nullptr;
    std::cout << "Пустой список: "; printList(h);
    std::cout << "Поиск в пустом списке: "
              << (findByValue(h, 10) ? "найден" : "nullptr") << '\n';
    h = pushFront(h, 20); h = pushFront(h, 10); h = pushBack(h, 30);
    std::cout << "После вставок в начало и конец: "; printList(h);
    std::cout << "Вставка 15 по позиции 1: " << insertAt(h, 1, 15) << '\n';
    std::cout << "Текущий список: "; printList(h);
    std::cout << "Длина: " << listLength(h) << '\n';
    std::cout << "Поиск 20: " << (findByValue(h, 20) ? "найден" : "нет") << '\n';
    std::cout << "Поиск 99: " << (findByValue(h, 99) ? "найден" : "nullptr") << '\n';
    std::cout << "Удаление головы 10: " << removeByValue(h, 10) << '\n';
    std::cout << "Удаление последнего 30: " << removeByValue(h, 30) << '\n';
    std::cout << "Удаление отсутствующего 99: " << removeByValue(h, 99) << '\n';
    std::cout << "После удалений: "; printList(h);
    std::cout << "Вставка по позиции 0: " << insertAt(h, 0, 5) << '\n';
    printList(h); clearList(h);
    std::cout << "После очистки: "; printList(h);
}
void runDuplicates() {
    Node* head = nullptr; Node* tail = nullptr; int x;
    std::cout << "Введите целые числа (0 завершает ввод):\n";
    while (std::cin >> x && x != 0) {
        Node* p = createNode(x);
        if (!head) head = tail = p; else { tail->next = p; tail = p; }
    }
    if (!std::cin) { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
    std::cout << "До удаления дубликатов: "; printList(head);
    removeDuplicates(head);
    std::cout << "После удаления дубликатов: "; printList(head);
    clearList(head);
}
void runBenchmark() {
    const int N = 10000;
    std::mt19937 gen(2026); std::uniform_int_distribution<int> dist(-100000, 100000);
    std::vector<int> values(N); for (int& x : values) x = dist(gen);
    int* a = new int[N]; int size = 0;
    auto a0 = std::chrono::steady_clock::now();
    for (int x : values) { for (int i = size; i > 0; --i) a[i] = a[i-1]; a[0] = x; ++size; }
    auto a1 = std::chrono::steady_clock::now();
    Node* h = nullptr; auto l0 = std::chrono::steady_clock::now();
    for (int x : values) h = pushFront(h, x);
    auto l1 = std::chrono::steady_clock::now();
    auto at = std::chrono::duration_cast<std::chrono::microseconds>(a1-a0).count();
    auto lt = std::chrono::duration_cast<std::chrono::microseconds>(l1-l0).count();
    std::cout << "Вставлено элементов: " << N << '\n'
              << "Вставка в начало массива: " << at << " мкс\n"
              << "Вставка в начало списка: " << lt << " мкс\n"
              << "Оценка сложности: массив O(N^2), список O(N).\n";
    delete[] a; clearList(h);
}
void runVariant7() {
    Node* head = nullptr; int x;
    std::cout << "Введите элементы списка (0 завершает ввод):\n";
    while (std::cin >> x && x != 0) head = pushBack(head, x);
    if (!std::cin) { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
    std::cout << "Список: "; printList(head);
    Node* mid = findMiddle(head);
    if (!mid) std::cout << "Список пуст, середины нет.\n";
    else std::cout << "Средний элемент: " << mid->data << '\n';
    clearList(head);
}
int main() {
    std::setlocale(LC_ALL, "");
    int choice;
    std::cout << "Лабораторная работа № 11. Связанный список. Вариант 7\n"
              << "1 — базовые операции (3.1)\n2 — удаление дубликатов (3.2)\n"
              << "3 — сравнение массива и списка (3.3)\n"
              << "4 — поиск середины за один проход (вариант 7)\n"
              << "0 — выполнить все разделы\nВыбор: ";
    if (!(std::cin >> choice)) return 1;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (choice == 0 || choice == 1) demoBasic();
    if (choice == 0 || choice == 2) runDuplicates();
    if (choice == 0 || choice == 3) runBenchmark();
    if (choice == 0 || choice == 4) runVariant7();
    if (choice < 0 || choice > 4) { std::cout << "Неизвестный пункт.\n"; return 1; }
    std::cout << "Создано узлов: " << createdNodes << ", удалено узлов: " << deletedNodes << '\n';
    std::cout << (createdNodes == deletedNodes ? "Все созданные узлы освобождены.\n" : "Обнаружено несоответствие счётчиков памяти.\n");
    return 0;
}