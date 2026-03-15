#include <iostream>
#include <fstream>
#include <cctype>
#include <Windows.h> 

using namespace std;

void ProcessTextFile(const char* inFileName, const char* outFileName) {
    ifstream fin(inFileName);

    // Перевірка, чи відкрився вхідний файл
    if (!fin.is_open()) {
        cout << "Помилка: не вдалося відкрити файл " << inFileName << " для читання." << endl;
        return;
    }

    ofstream fout(outFileName);

    // Перевірка, чи відкрився вихідний файл
    if (!fout.is_open()) {
        cout << "Помилка: не вдалося відкрити файл " << outFileName << " для запису." << endl;
        fin.close();
        return;
    }

    char ch;
    bool spaceFound = false;

    // Читаємо файл по одному символу
    while (fin.get(ch)) {
        if (spaceFound) {
            fout.put(ch);
        }
        else {
            if (ch == ' ') {
                spaceFound = true;
                fout.put(ch);
            }
            else {
                if (isalpha((unsigned char)ch)) {
                    fout.put(ch);
                }
            }
        }
    }

    fin.close();
    fout.close();

    cout << "Опрацювання завершено! Результат збережено у файл " << outFileName << endl;
}

int main() {
    // Змінюємо кодування консолі для правильного відображення кирилиці
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char inFile[100];
    char outFile[100];

    cout << "Введіть ім'я файлу t1 для читання (наприклад, t1.txt): ";
    cin >> inFile;

    cout << "Введіть ім'я файлу t2 для запису результату (наприклад, t2.txt): ";
    cin >> outFile;

    ProcessTextFile(inFile, outFile);

    return 0;
}