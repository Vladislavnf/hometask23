#include <iostream>
#include <fstream>
using namespace std;


class FileHandler {
public:
    virtual void Display(const char* path) {
        ifstream file(path, ios::in);
        if (!file.is_open()) {
            cout << "Не вдалося відкрити файл!" << endl;
            return;
        }
        char ch;
        while (file.get(ch)) {
            cout << ch;
        }
        cout << endl;
        file.close();
    }
    virtual ~FileHandler() {}
};


class AsciiFileHandler : public FileHandler {
public:
    void Display(const char* path) override {
        ifstream file(path, ios::in);
        if (!file.is_open()) {
            cout << "Не вдалося відкрити файл!" << endl;
            return;
        }
        char ch;
        while (file.get(ch)) {
            cout << (int)(unsigned char)ch << " ";
        }
        cout << endl;
        file.close();
    }
};


class BinaryFileHandler : public FileHandler {
public:
    void Display(const char* path) override {
        ifstream file(path, ios::in);
        if (!file.is_open()) {
            cout << "Не вдалося відкрити файл!" << endl;
            return;
        }
        char ch;
        while (file.get(ch)) {
            unsigned char byte = static_cast<unsigned char>(ch);
            for (int i = 7; i >= 0; --i) {
                cout << ((byte >> i) & 1);
            }
            cout << " ";
        }
        cout << endl;
        file.close();
    }
};

int main() {
    const char* path = "test.txt"; // Вкажіть тут ваш файл

    FileHandler* base = new FileHandler();
    FileHandler* ascii = new AsciiFileHandler();
    FileHandler* binary = new BinaryFileHandler();

    cout << "Звичайний вивід:" << endl;
    base->Display(path);

    cout << "\nASCII-коди:" << endl;
    ascii->Display(path);

    cout << "\nДвійковий вигляд:" << endl;
    binary->Display(path);

    delete base;
    delete ascii;
    delete binary;

    return 0;
}