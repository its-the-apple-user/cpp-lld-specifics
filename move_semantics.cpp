#include <iostream>
#include <string>
#include <cstring> // For std::strlen, std::strcpy
#include <vector>
#include <utility> // For std::move

class MyString {
private:
    char* data;
    size_t length;

public:
    // Default Constructor
    MyString() : data(nullptr), length(0) {
        std::cout << "Default Constructor" << std::endl;
    }

    // Parameterized Constructor
    MyString(const char* str) {
        std::cout << "Parameterized Constructor: " << (str ? str : "nullptr") << std::endl;
        if (str) {
            length = std::strlen(str);
            data = new char[length + 1];
            std::strcpy(data, str);
        } else {
            data = nullptr;
            length = 0;
        }
    }

    // Copy Constructor
    MyString(const MyString& other) : length(other.length) {
        std::cout << "Copy Constructor: " << (other.data ? other.data : "nullptr") << std::endl;
        if (other.data) {
            data = new char[length + 1];
            std::strcpy(data, other.data);
        } else {
            data = nullptr;
        }
    }

    // Copy Assignment Operator
    MyString& operator=(const MyString& other) {
        std::cout << "Copy Assignment: " << (other.data ? other.data : "nullptr") << std::endl;
        if (this == &other) return *this;
        delete[] data;
        length = other.length;
        if (other.data) {
            data = new char[length + 1];
            std::strcpy(data, other.data);
        } else {
            data = nullptr;
        }
        return *this;
    }

    // Move Constructor
    MyString(MyString&& other) noexcept : data(other.data), length(other.length) {
        std::cout << "Move Constructor: " << (other.data ? other.data : "nullptr") << std::endl;
        other.data = nullptr; // Crucial: "steal" the resource and nullify source
        other.length = 0;
    }

    // Move Assignment Operator
    MyString& operator=(MyString&& other) noexcept {
        std::cout << "Move Assignment: " << (other.data ? other.data : "nullptr") << std::endl;
        if (this == &other) return *this;
        delete[] data; // Release current resource

        data = other.data;    // Steal resource
        length = other.length;

        other.data = nullptr; // Nullify source
        other.length = 0;

        return *this;
    }

    // Destructor
    ~MyString() {
        std::cout << "Destructor: " << (data ? data : "nullptr") << std::endl;
        delete[] data;
    }

    // Accessor
    const char* c_str() const {
        return data ? data : "";
    }
};

// Function returning MyString by value (will trigger move semantics)
MyString createMyString(const char* text) {
    return MyString(text); // Return value optimization (RVO) or move
}

int main() {
    std::cout << "--- Initializations ---" << std::endl;
    MyString s1("Hello"); // Parameterized constructor

    std::cout << "\n--- Copying (lvalue) ---" << std::endl;
    MyString s2 = s1;     // Copy constructor (s1 is an lvalue)

    std::cout << "\n--- Moving (rvalue) ---" << std::endl;
    MyString s3 = MyString("World"); // MyString("World") is an rvalue, so Move Constructor
                                     // (or copy elision - RVO - might optimize this away entirely)

    std::cout << "\n--- Copy Assignment (lvalue) ---" << std::endl;
    MyString s4("Initial");
    s4 = s1; // s1 is an lvalue, so Copy Assignment

    std::cout << "\n--- Move Assignment (rvalue) ---" << std::endl;
    MyString s5("Temp");
    s5 = MyString("New Value"); // MyString("New Value") is an rvalue, so Move Assignment

    std::cout << "\n--- std::move (forcing rvalue) ---" << std::endl;
    MyString s6("Original");
    MyString s7 = std::move(s6); // std::move casts s6 to an rvalue, so Move Constructor
    std::cout << "s6 after move: " << s6.c_str() << std::endl; // s6 is now in a valid but unspecified state (empty)

    std::cout << "\n--- Function Return Value Optimization (RVO) / Move Semantics ---" << std::endl;
    // The compiler often optimizes away copies/moves for return values (RVO/NRVO).
    // If RVO happens, you might not see "Parameterized" then "Move Constructor".
    // Instead, the object is constructed directly in the destination.
    MyString s8 = createMyString("FunctionCreated");

    std::cout << "\n--- Vector Push Back ---" << std::endl;
    std::vector<MyString> myStringsVec;
    myStringsVec.reserve(2); // Reserve space to avoid reallocations
    myStringsVec.push_back(MyString("VectorElem1")); // Rvalue, so Move Constructor (or RVO)
    myStringsVec.push_back(s2);                       // Lvalue, so Copy Constructor

    std::cout << "\n--- End of Main ---" << std::endl;
    return 0; // Destructors called
}
