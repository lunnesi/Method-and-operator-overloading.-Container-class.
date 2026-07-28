#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <string>

class CStr {
    char* str;

    char* genRandom(std::size_t len) {
        if (len <= 0) len = 1;
        if (len > 20) len = 20;
        char* p = new char[len + 1];
        for (std::size_t i = 0; i < len; ++i) {
            p[i] = 'a' + std::rand() % 26;
        }
        p[len] = '\0';
        return p;
    }

public:
    CStr() {
        std::size_t len = 1 + std::rand() % 20;
        str = genRandom(len);
    }

    CStr(const char* s) {
        if (!s) {
            str = new char[1];
            str[0] = '\0';
        }
        else {
            str = new char[strlen(s) + 1];
            std::strcpy(str, s);
        }
    }

    CStr(std::size_t len) {
        if (len == 0) len = 1;
        if (len > 20) len = 20;
        str = genRandom(len);
    }

    CStr(const CStr& other) { 
        str = new char[strlen(other.str) + 1];
        std::strcpy(str, other.str);
    }

    ~CStr() {
        delete[] str;
    }

    CStr& operator=(const CStr& other) { 
        if (this == &other) return *this;
        delete[] str;
        str = new char[strlen(other.str) + 1];
        std::strcpy(str, other.str);
        return *this;
    }

    CStr& operator=(const char* s) {
        delete[] str;
        if (!s) {
            str = new char[1];
            str[0] = '\0';
        }
        else {
            str = new char[strlen(s) + 1];
            std::strcpy(str, s);
        }
        return *this;
    }

    CStr operator+(const CStr& other) const {
        std::size_t len1 = std::strlen(str);
        std::size_t len2 = std::strlen(other.str);
        char* buf = new char[len1 + len2 + 1];
        std::strcpy(buf, str);
        std::strcpy(buf + len1, other.str);
        CStr res(buf);
        delete[] buf;
        return res;
    }

    CStr& operator+=(const CStr& other) { 
        std::size_t len1 = std::strlen(str);
        std::size_t len2 = std::strlen(other.str);
        char* buf = new char[len1 + len2 + 1];
        std::strcpy(buf, str);
        std::strcpy(buf + len1, other.str);
        delete[] str;
        str = buf;
        return *this;
    }

    bool operator>(const CStr& other) const {
        return std::strcmp(str, other.str) > 0;
    }

    char& operator[](std::size_t idx) {
        if (idx < std::strlen(str)) {
            return str[idx];
        }
    }

    const char& operator[](std::size_t idx) const { 
        if (idx < std::strlen(str)) {
            return str[idx];
        }
    }

    size_t length() const {
        return std::strlen(str);
    }

    friend std::ostream& operator<<(std::ostream& os, const CStr& s);
    friend std::istream& operator>>(std::istream& is, CStr& s);
};

std::ostream& operator<<(std::ostream& os, const CStr& s) {
    os << s.str;
    return os;
}

std::istream& operator>>(std::istream& is, CStr& s) {
    std::string tmp;
    is >> tmp;
    s = tmp.c_str();
    return is;
}

class CStrArray {
    CStr** arr;
    std::size_t capacity;
    std::size_t size_;

public:
    CStrArray(std::size_t cap) : capacity(cap), size_(0) {
        arr = new CStr * [capacity];
        for (std::size_t i = 0; i < capacity; ++i) arr[i] = nullptr;
    }

    ~CStrArray() {
        delete[] arr;
    }

    CStrArray& operator+=(CStr* p) {
        if (size_ < capacity) {
            arr[size_++] = p;
        }
        else {
            std::cerr << "CStrArray full, cannot add more elements\n";
        }
        return *this;
    }

    CStr* operator[](std::size_t idx) const {
        if (idx < capacity) return arr[idx];
    }

    void sortByContent() {
        if (size_ < 2) return;
        for (std::size_t i = 0; i < size_ - 1; ++i) {
            for (std::size_t j = 0; j < size_ - 1 - i; ++j) {
                if (*arr[j] > *arr[j + 1]) {
                    CStr* tmp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = tmp;
                }
            }
        }
    }


    void sortByLength() {
        if (size_ < 2) return;
        for (std::size_t i = 0; i < size_ - 1; ++i) {
            for (std::size_t j = 0; j < size_ - 1 - i; ++j) {
                if (arr[j]->length() > arr[j + 1]->length()) {
                    CStr* tmp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = tmp;
                }
            }
        }
    }

    bool isSortedByContent() const {
        if (size_ < 2) return true;
        for (std::size_t i = 0; i + 1 < size_; ++i) {
            if (*(arr[i]) > *(arr[i + 1])) return false;
        }
        return true;
    }

    friend std::ostream& operator<<(std::ostream& os, const CStrArray& a);
};

std::ostream& operator<<(std::ostream& os, const CStrArray& a) {
    for (std::size_t i = 0; i < a.size_; ++i) {
        os << "[" << i + 1 << "]: ";
        if (a.arr[i]) os <<"'"<< * (a.arr[i]);
        else os << "(null)";
        os <<"'"<<"\n";
    }
    return os;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    CStrArray arr(10);
    CStr* arrdin = new CStr[3];


    CStr* p1 = new CStr("apple");
    CStr* p2 = new CStr(31);
    CStr* p3 = new CStr(3);
    CStr* p4 = new CStr("orange");
    CStr* p5 = new CStr("one");
    CStr* p6 = new CStr("house");
    CStr* p7 = new CStr(*p1 + *p2);
    CStr* p8 = new CStr("FIRST");
    (*p8) += *p5;

    CStr s1("HI");
    CStr s2(25);

    arr += p1;
    arr += p2;
    arr += p3;
    arr += p4;
    arr += p5;
    arr += p6;
    arr += p7;
    arr += p8;
    arr += &s1;
    arr += &s2;

    std::cout << "Initial array:\n" << arr << std::endl;

    CStr staticArr[3] = { CStr("orange"), CStr(5), CStr("grape") };

    std::cout << "Static array:\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "[" << i + 1 << "]: " << staticArr[i] << "\n";
    }
    std::cout << std::endl;

    arr.sortByContent();
    std::cout << "After sortByContent (isSorted = " << (arr.isSortedByContent() ? "true" : "false") << "):\n" << arr << std::endl;

    arr.sortByLength();
    std::cout << "After sortByLength:\n" << arr << std::endl;


    CStr q;
    CStr c1;

    CStr k(s1);

    CStr a = s1;
    CStr c = "Text";
    CStr n = a + c;


    CStrArray arr3(5);
    arr3 += &a;
    std::cout << *arr3[0];


   


    

    delete p1;
    delete p2;
    delete p3;
    delete p4;
    delete p5;
    delete p6;
    delete p8;

    return 0;
}
