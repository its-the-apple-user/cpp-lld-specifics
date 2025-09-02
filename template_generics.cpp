#include <bits/stdc++.h>

// --- Function Template ---
template <typename T>
T add(T a, T b) {
    return a + b;
}

// Function template with multiple type parameters
template <typename T1, typename T2>
auto multiply(T1 a, T2 b) {
    return a * b; // Return type deduced by compiler (C++11 'auto')
}

// Function template that works with arrays (non-type parameter)
template <typename T, std::size_t Size>
void printArray(const T (&arr)[Size]) {
    std::cout << "Array elements (" << Size << "): ";
    for (std::size_t i = 0; i < Size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

// --- Class Template ---
template <typename T, int Capacity>
class StaticArray {
private:
    T data[Capacity];
    int currentSize;

public:
    StaticArray() : currentSize(0) {}

    void addElement(const T& element) {
        if (currentSize < Capacity) {
            data[currentSize++] = element;
            std::cout << "Added: " << element << std::endl;
        } else {
            std::cout << "Array is full! Cannot add " << element << std::endl;
        }
    }

    T getElement(int index) const {
        if (index >= 0 && index < currentSize) {
            return data[index];
        }
        // In a real scenario, you'd throw an exception or handle this more robustly
        std::cerr << "Error: Index out of bounds!" << std::endl;
        return T(); // Return default-constructed T
    }

    void printElements() const {
        std::cout << "Elements in StaticArray (" << currentSize << "/" << Capacity << "): ";
        for (int i = 0; i < currentSize; ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    int size() const {
        return currentSize;
    }
};

// --- Template Specialization (Optional, for specific types) ---
// Sometimes you need a different implementation for a specific type.
template <> // Full specialization for const char*
const char* add<const char*>(const char* a, const char* b) {
    // This is a simplified example. Real string concatenation is complex.
    // This would lead to memory leaks if not managed carefully.
    // For demonstration purposes only.
    std::cout << "Specialized add for const char* called." << std::endl;
    std::string temp = std::string(a) + std::string(b);
    char* result = new char[temp.length() + 1];
    std::strcpy(result, temp.c_str());
    return result; // WARNING: Memory leak if not deleted by caller
}


int main() {
    // Using function templates
    std::cout << "add(5, 3) = " << add(5, 3) << std::endl; // T deduced as int
    std::cout << "add(5.5, 3.2) = " << add(5.5, 3.2) << std::endl; // T deduced as double
    std::cout << "add(std::string(\"Hello \"), std::string(\"World\")) = "
              << add(std::string("Hello "), std::string("World")) << std::endl; // T deduced as std::string

    // Using specialized function template (be careful with memory management!)
    const char* s1 = "Good";
    const char* s2 = "Morning";
    const char* combined = add(s1, s2);
    std::cout << "add(\"Good\", \"Morning\") = " << combined << std::endl;
    delete[] combined; // Clean up memory from specialization

    std::cout << "multiply(4, 2.5) = " << multiply(4, 2.5) << std::endl; // T1=int, T2=double, returns double

    int intArray[] = {1, 2, 3, 4, 5};
    printArray(intArray); // T=int, Size=5 deduced

    double doubleArray[] = {1.1, 2.2, 3.3};
    printArray(doubleArray); // T=double, Size=3 deduced

    std::cout << "\n--- Using Class Templates ---" << std::endl;
    StaticArray<int, 5> intArrayContainer;
    intArrayContainer.addElement(10);
    intArrayContainer.addElement(20);
    intArrayContainer.addElement(30);
    intArrayContainer.addElement(40);
    intArrayContainer.addElement(50);
    intArrayContainer.addElement(60); // Array is full
    intArrayContainer.printElements();

    StaticArray<std::string, 3> stringArrayContainer;
    stringArrayContainer.addElement("Apple");
    stringArrayContainer.addElement("Banana");
    stringArrayContainer.addElement("Cherry");
    stringArrayContainer.printElements();

    std::cout << "First string: " << stringArrayContainer.getElement(0) << std::endl;
    stringArrayContainer.getElement(5); // Index out of bounds

    // Using STL algorithms (which are templates!)
    std::vector<int> numbers = {5, 2, 8, 1, 9};
    std::sort(numbers.begin(), numbers.end()); // sort is a function template
    std::cout << "\nSorted numbers: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    return 0;
}
