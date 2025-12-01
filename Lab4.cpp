

#include <iostream>
#include <algorithm>
#include <stdexcept>

class DynamicArray {
protected:
    int* data;
    int size;

    bool isValidValue(int value) const {
        return (value >= -100 && value <= 100);
    }

    bool isValidIndex(int index) const {
        return (index >= 0 && index < size);
    }

public:
    DynamicArray(int size = 0) : size(size) {
        data = new int[size]();
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        std::copy(other.data, other.data + size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            std::copy(other.data, other.data + size, data);
        }
        return *this;
    }

    int getValue(int index) const {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    void setValue(int index, int value) {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of range");
        }
        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }
        data[index] = value;
    }

    void push(int value) {
        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }

        int* newData = new int[size + 1];
        std::copy(data, data + size, newData);
        newData[size] = value;
        delete[] data;
        data = newData;
        ++size;
    }

    void add(const DynamicArray& other) {
        for (int i = 0; i < size; ++i) {
            int otherValue = (i < other.size) ? other.data[i] : 0;
            data[i] += otherValue;
        }
    }

    void subtract(const DynamicArray& other) {
        for (int i = 0; i < size; ++i) {
            int otherValue = (i < other.size) ? other.data[i] : 0;
            data[i] -= otherValue;
        }
    }

    void print() const {
        std::cout << "[";
        for (int i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }

    int getSize() const { return size; }
};

class ExtendedArray : public DynamicArray {
public:
    using DynamicArray::DynamicArray;

    double average() const {
        if (size == 0) return 0.0;

        double sum = 0;
        for (int i = 0; i < size; ++i) {
            sum += data[i];
        }
        return sum / size;
    }

    double median() const {
        if (size == 0) return 0.0;

        int* temp = new int[size];
        std::copy(data, data + size, temp);
        std::sort(temp, temp + size);

        double result;
        if (size % 2 == 0) {
            result = (temp[size/2 - 1] + temp[size/2]) / 2.0;
        } else {
            result = temp[size/2];
        }

        delete[] temp;
        return result;
    }

    int minElement() const {
        if (size == 0) throw std::logic_error("Array is empty");

        int minVal = data[0];
        for (int i = 1; i < size; ++i) {
            if (data[i] < minVal) {
                minVal = data[i];
            }
        }
        return minVal;
    }

    int maxElement() const {
        if (size == 0) throw std::logic_error("Array is empty");

        int maxVal = data[0];
        for (int i = 1; i < size; ++i) {
            if (data[i] > maxVal) {
                maxVal = data[i];
            }
        }
        return maxVal;
    }
};

int main() {
    std::cout << "=== Testing ExtendedArray (PZ4) ===" << std::endl;
    ExtendedArray arr(5);
    arr.setValue(0, 10);
    arr.setValue(1, -5);
    arr.setValue(2, 50);
    arr.setValue(3, 75);
    arr.setValue(4, -25);

    std::cout << "Array: ";
    arr.print();

    std::cout << "Average: " << arr.average() << std::endl;
    std::cout << "Median: " << arr.median() << std::endl;
    std::cout << "Min element: " << arr.minElement() << std::endl;
    std::cout << "Max element: " << arr.maxElement() << std::endl;

    std::cout << "\n=== Testing PZ2 methods ===" << std::endl;

    arr.push(100);
    std::cout << "After push(100): ";
    arr.print();

    ExtendedArray arr2(3);
    arr2.setValue(0, 5);
    arr2.setValue(1, 15);
    arr2.setValue(2, -10);

    std::cout << "Second array: ";
    arr2.print();

    arr.add(arr2);
    std::cout << "After adding second array: ";
    arr.print();

    ExtendedArray arr3 = arr;
    std::cout << "Copied array: ";
    arr3.print();

    try {
        arr.setValue(0, 150);
    } catch (const std::invalid_argument& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }

    try {
        arr.getValue(100);
    } catch (const std::out_of_range& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }

    return 0;
}
