#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "DynamicArray.hpp"
#include "SinglyLinkedList.hpp"
#include "DoublyLinkedList.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "HashTable.hpp"
#include "AVLTree.hpp"

using namespace std;

const string BIN_FILE = "data.bin";

static int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) return 0;
        try { return stoi(line); }
        catch (...) { cout << "Error: enter a number\n"; }
    }
}

static void demoArray() {
    DynamicArray a;
    int n = readInt("Сколько элементов добавить в массив: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите элемент " << i + 1 << ": ";
        string val;
        getline(cin, val);
        a.push_back(val);
    }
    cout << "Размер: " << a.size() << "\n";
    cout << "Элементы: ";
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << " ";
    cout << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    a.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    DynamicArray loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    cout << "Элементы загруженной структуры: ";
    for (size_t i = 0; i < loaded.size(); ++i) cout << loaded[i] << " ";
    cout << "\n";

    a.clear();
}

static void demoSinglyList() {
    SinglyLinkedList l;
    int n = readInt("Сколько элементов добавить в односвязный список: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите элемент " << i + 1 << ": ";
        string val;
        getline(cin, val);
        l.push_back(val);
    }
    cout << "Размер: " << l.size() << "\n";
    cout << "Элементы: ";
    for (size_t i = 0; i < l.size(); ++i) cout << l.at(i) << " ";
    cout << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    l.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    SinglyLinkedList loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    cout << "Элементы загруженной структуры: ";
    for (size_t i = 0; i < loaded.size(); ++i) cout << loaded.at(i) << " ";
    cout << "\n";

    l.clear();
}

static void demoDoublyList() {
    DoublyLinkedList l;
    int n = readInt("Сколько элементов добавить в двусвязный список: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите элемент " << i + 1 << ": ";
        string val;
        getline(cin, val);
        l.push_back(val);
    }
    cout << "Размер: " << l.size() << "\n";
    cout << "Элементы: ";
    for (size_t i = 0; i < l.size(); ++i) cout << l.at(i) << " ";
    cout << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    l.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    DoublyLinkedList loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    cout << "Элементы загруженной структуры: ";
    for (size_t i = 0; i < loaded.size(); ++i) cout << loaded.at(i) << " ";
    cout << "\n";

    l.clear();
}

static void demoStack() {
    Stack s; 
    int n = readInt("Сколько элементов положить в стек: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите элемент " << i + 1 << ": ";
        string val;
        getline(cin, val);
        s.push(val);
    }
    cout << "Размер: " << s.size() << "\n";
    if (!s.empty()) cout << "Верхний элемент (top): " << s.top() << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    s.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    Stack loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    if (!loaded.empty()) cout << "Верхний элемент загруженной структуры: " << loaded.top() << "\n";

    s.clear();
}

static void demoQueue() {
    Queue q;
    int n = readInt("Сколько элементов поставить в очередь: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите элемент " << i + 1 << ": ";
        string val;
        getline(cin, val);
        q.push(val);
    }
    cout << "Размер: " << q.size() << "\n";
    if (!q.empty()) cout << "Первый элемент (front): " << q.front() << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    q.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    Queue loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    if (!loaded.empty()) cout << "Первый элемент загруженной структуры: " << loaded.front() << "\n";

    q.clear();
}

static void demoHashTable() {
    HashTable<int> h;
    int n = readInt("Сколько пар (key, value) добавить: ");
    for (int i = 0; i < n; ++i) {
        cout << "Введите ключ (строка): ";
        string k;
        getline(cin, k);
        int v = readInt("Введите значение (число): ");
        h.insert(k, v);
    }
    cout << "Размер: " << h.size() << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    h.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    HashTable<int> loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";

    h.clear();
}

static void demoAVL() {
    AVLTree t;
    int n = readInt("Сколько элементов добавить в AVL: ");
    for (int i = 0; i < n; ++i) {
        int v = readInt("Введите значение: ");
        t.insert(v); 
    }
    cout << "Размер: " << t.size() << "\n";
    cout << "Элементы (по возрастанию): ";
    std::vector<int> in = t.inorder();
    for (int x : in) cout << x << " ";
    cout << "\n";

    cout << "\n[Сериализация] Сохраняем в файл " << BIN_FILE << endl;
    t.saveBinary(BIN_FILE);

    cout << "[Десериализация] Загружаем из файла в новую структуру..." << endl;
    AVLTree loaded;
    loaded.loadBinary(BIN_FILE);
    cout << "Размер загруженной структуры: " << loaded.size() << "\n";
    cout << "Элементы загруженной структуры: ";
    std::vector<int> in_loaded = loaded.inorder();
    for (int x : in_loaded) cout << x << " ";
    cout << "\n";

    t.clear();
}

int main() {
    while (true) {
        cout << "\nСтруктуры данных:\n";
        cout << "1. Массив\n";
        cout << "2. Односвязный список\n";
        cout << "3. Двусвязный список\n";
        cout << "4. Стек\n";
        cout << "5. Очередь\n";
        cout << "6. Хэш-таблица\n";
        cout << "7. АВЛ дерево\n";
        cout << "0. Выход\n";
        int choice = readInt("Выбор: ");
        switch (choice) {
            case 0: return 0;
            case 1: demoArray(); break;
            case 2: demoSinglyList(); break;
            case 3: demoDoublyList(); break;
            case 4: demoStack(); break;
            case 5: demoQueue(); break;
            case 6: demoHashTable(); break;
            case 7: demoAVL(); break;
            default: cout << "Нет такого пункта\n";
        }
    }
}