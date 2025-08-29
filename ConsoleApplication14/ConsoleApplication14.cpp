// ConsoleApplication14.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//#include <iostream>
//#include <string>
//using namespace std;
//
//class Pet {
//protected:
//    string name;
//    string characteristic;
//public:
//    Pet(const string& n, const string& ch) : name(n), characteristic(ch) {}
//
//    virtual void ShowInfo() const {
//        cout << "Тварина: " << name << ", Характеристика: " << characteristic << endl;
//    }
//
//    virtual ~Pet() {}
//};
//
//class Dog : public Pet {
//public:
//    Dog(const string& n, const string& ch) : Pet(n, ch) {}
//    void ShowInfo() const override {
//        cout << "Собака: " << name << ", Особливість: " << characteristic << endl;
//    }
//};
//
//class Cat : public Pet {
//public:
//    Cat(const string& n, const string& ch) : Pet(n, ch) {}
//    void ShowInfo() const override {
//        cout << "Кішка: " << name << ", Особливість: " << characteristic << endl;
//    }
//};
//
//class Parrot : public Pet {
//public:
//    Parrot(const string& n, const string& ch) : Pet(n, ch) {}
//    void ShowInfo() const override {
//        cout << "Папуга: " << name << ", Особливість: " << characteristic << endl;
//    }
//};
//
//int main() {
//    Dog d("Бобік", "Вірний друг");
//    Cat c("Мурка", "Любить спати");
//    Parrot p("Кеша", "Може говорити");
//
//    d.ShowInfo();
//    c.ShowInfo();
//    p.ShowInfo();
//
//    return 0;
//}
//

// Task 2

#include <iostream>
using namespace std;

class MyString {
protected:
    char* str;
    size_t length;
public:
    // 1) Конструктор без параметрів
    MyString() : str(nullptr), length(0) {}

    // 2) Конструктор з C-рядка
    MyString(const char* s) {
        if (!s) { // якщо null
            str = nullptr;
            length = 0;
            return;
        }
        length = 0;
        while (s[length] != '\0') length++; // власний strlen

        str = new char[length + 1];
        for (size_t i = 0; i < length; i++) str[i] = s[i];
        str[length] = '\0';
    }

    // 3) Конструктор копіювання
    MyString(const MyString& other) {
        length = other.length;
        str = new char[length + 1];
        for (size_t i = 0; i < length; i++) str[i] = other.str[i];
        str[length] = '\0';
    }

    // 4) Оператор присвоєння
    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] str;
            length = other.length;
            str = new char[length + 1];
            for (size_t i = 0; i < length; i++) str[i] = other.str[i];
            str[length] = '\0';
        }
        return *this;
    }

    // 5) Отримання довжини
    size_t size() const { return length; }

    // 6) Очищення рядка
    void clear() {
        delete[] str;
        str = nullptr;
        length = 0;
    }

    // 7) Деструктор
    virtual ~MyString() { delete[] str; }

    // 8) Конкатенація
    MyString operator+(const MyString& other) const {
        MyString temp;
        temp.length = length + other.length;
        temp.str = new char[temp.length + 1];

        // копіюємо перший
        for (size_t i = 0; i < length; i++) temp.str[i] = str[i];
        // додаємо другий
        for (size_t j = 0; j < other.length; j++) temp.str[length + j] = other.str[j];

        temp.str[temp.length] = '\0';
        return temp;
    }

    MyString& operator+=(const MyString& other) {
        char* newStr = new char[length + other.length + 1];
        for (size_t i = 0; i < length; i++) newStr[i] = str[i];
        for (size_t j = 0; j < other.length; j++) newStr[length + j] = other.str[j];
        newStr[length + other.length] = '\0';

        delete[] str;
        str = newStr;
        length += other.length;
        return *this;
    }

    // 9) Порівняння
    bool operator==(const MyString& other) const {
        if (length != other.length) return false;
        for (size_t i = 0; i < length; i++)
            if (str[i] != other.str[i]) return false;
        return true;
    }

    bool operator!=(const MyString& other) const {
        return !(*this == other);
    }

    // Для виводу
    friend ostream& operator<<(ostream& os, const MyString& s) {
        if (s.str) os << s.str;
        return os;
    }
};

// --- Бітовий рядок ---
class BitString : public MyString {
public:
    // 1) Конструктор без параметрів
    BitString() : MyString() {}

    // 2) Конструктор з C-рядка
    BitString(const char* s) {
        if (isValid(s)) {
            length = 0;
            while (s[length] != '\0') length++;
            str = new char[length + 1];
            for (size_t i = 0; i < length; i++) str[i] = s[i];
            str[length] = '\0';
        }
        else {
            str = nullptr;
            length = 0;
        }
    }

    // 3) Конструктор копіювання
    BitString(const BitString& other) : MyString(other) {}

    // 4) Оператор присвоєння
    BitString& operator=(const BitString& other) {
        MyString::operator=(other);
        return *this;
    }

    // 5) Деструктор
    ~BitString() {}

    // 6) Зміна знаку (додатковий код)
    void negate() {
        if (!str) return;
        // інверсія
        for (size_t i = 0; i < length; i++)
            str[i] = (str[i] == '0') ? '1' : '0';

        // додаємо 1
        for (int i = length - 1; i >= 0; i--) {
            if (str[i] == '0') {
                str[i] = '1';
                break;
            }
            else {
                str[i] = '0';
            }
        }
    }

    // 7) Складання
    BitString operator+(const BitString& other) const {
        int a = toInt();
        int b = other.toInt();
        int sum = a + b;
        return fromInt(sum, max(length, other.length) + 1);
    }

    BitString& operator+=(const BitString& other) {
        *this = *this + other;
        return *this;
    }

    // 8) Перевірка на рівність
    bool operator==(const BitString& other) const {
        return MyString::operator==(other);
    }
    bool operator!=(const BitString& other) const {
        return !(*this == other);
    }

private:
    bool isValid(const char* s) {
        if (!s) return false;
        for (size_t i = 0; s[i] != '\0'; i++)
            if (s[i] != '0' && s[i] != '1') return false;
        return true;
    }

    int toInt() const {
        if (!str) return 0;
        int value = 0;
        for (size_t i = 0; i < length; i++) {
            value = value * 2 + (str[i] - '0');
        }
        if (str[0] == '1') { // знак
            value -= (1 << length);
        }
        return value;
    }

    BitString fromInt(int num, size_t bits) const {
        char* buf = new char[bits + 1];
        unsigned mask = 1 << (bits - 1);
        for (size_t i = 0; i < bits; i++) {
            buf[i] = (num & mask) ? '1' : '0';
            mask >>= 1;
        }
        buf[bits] = '\0';
        BitString res(buf);
        delete[] buf;
        return res;
    }
};

// --- Тест ---
int main() {
    cout << "=== Тест MyString ===" << endl;
    MyString s1("Hello");
    MyString s2(" World");
    MyString s3 = s1 + s2;
    cout << "s3: " << s3 << endl;

    s1 += s2;
    cout << "s1+=s2: " << s1 << endl;

    cout << "s1==s3 ? " << (s1 == s3 ? "так" : "ні") << endl;

    cout << "\n=== Тест BitString ===" << endl;
    BitString b1("0110"); // 6
    BitString b2("0011"); // 3
    BitString b3 = b1 + b2;
    cout << "b1+b2 = " << b3 << endl;

    b1.negate();
    cout << "negate(b1) = " << b1 << endl;

    return 0;
}