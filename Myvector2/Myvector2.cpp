#include <iostream>  
#include <algorithm>  
#include <stdexcept>  

using namespace std;

class MyVector {
private:
    int* data;
    size_t size;

public:

    MyVector() : data(nullptr), size(0) {}

    MyVector(size_t n) : size(n) {
        data = new int[size];
        for (size_t i = 0; i < size; ++i) data[i] = 0;
    }

    MyVector(const MyVector& other) : size(other.size) {
        data = new int[size];
        copy(other.data, other.data + size, data);
    }

    MyVector(MyVector&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }

    MyVector& operator=(const MyVector& other) {
        if (this == &other) return *this;
        delete[] data;
        size = other.size;
        data = new int[size];
        copy(other.data, other.data + size, data);
        return *this;
    }

    ~MyVector() {
        delete[] data;
    }

    MyVector& operator++() {
        int* newData = new int[size + 1];
        copy(data, data + size, newData);
        newData[size] = 0;
        delete[] data;
        data = newData;
        ++size;
        return *this;
    }

    MyVector& operator--() {
        if (size == 0) return *this;
        int* newData = new int[size - 1];
        copy(data, data + size - 1, newData);
        delete[] data;
        data = newData;
        --size;
        return *this;
    }

    void print() const {
        for (size_t i = 0; i < size; ++i) {
            cout << data[i] << " ";
        }
        cout << "\n";
    }

    int& operator[](size_t index) {
        if (index >= size) {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= size) {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }
};

int main() {
    MyVector v1(3);
    v1.print();

    ++v1;
    v1.print();

    --v1;
    v1.print();

    MyVector v2 = v1;
    v2.print();

    MyVector v3 = move(v1);
    v3.print();

    v3[0] = 10;
    v3.print();

    return 0;
}
