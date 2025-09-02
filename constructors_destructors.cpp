#include <bits/stdc++.h>

class MyString {
private:
    char* data;
    size_t length;

public:
    // 1. Default Constructor
    MyString() : data(nullptr), length(0) {
        std::cout << "Default Constructor called." << std::endl;
    }

    // 2. Parameterized Constructor
    MyString(const char* str) {
        std::cout << "Parameterized Constructor called for: " << (str ? str : "nullptr") << std::endl;
        if (str) {
            length = std::strlen(str);
            data = new char[length + 1];
            std::strcpy(data, str);
        } else {
            data = nullptr;
            length = 0;
        }
    }

    // Explicit constructor: prevents implicit conversion from const char* to MyString
    // Example: MyString s = "hello"; // This would be an error if constructor is explicit
    explicit MyString(int num) : MyString(std::to_string(num).c_str()) {
        std::cout << "Explicit int constructor called for: " << num << std::endl;
    }

    // 3. Copy Constructor (Deep Copy)
    MyString(const MyString& other) : length(other.length) {
        std::cout << "Copy Constructor called for: " << (other.data ? other.data : "nullptr") << std::endl;
        if (other.data) {
            data = new char[length + 1];
            std::strcpy(data, other.data);
        } else {
            data = nullptr;
        }
    }

    // 4. Copy Assignment Operator (Deep Copy + Self-Assignment Check + Strong Exception Safety)
    MyString& operator=(const MyString& other) {
        std::cout << "Copy Assignment Operator called for: " << (other.data ? other.data : "nullptr") << std::endl;
        if (this == &other) { // Self-assignment check
            return *this;
        }

        // Clean up existing resources first
        delete[] data;

        // Allocate new resources and copy
        length = other.length;
        if (other.data) {
            data = new char[length + 1];
            std::strcpy(data, other.data);
        } else {
            data = nullptr;
        }
        return *this;
    }

    // 5. Move Constructor (C++11)
    MyString(MyString&& other) noexcept : data(other.data), length(other.length) {
        std::cout << "Move Constructor called for: " << (other.data ? other.data : "nullptr") << std::endl;
        other.data = nullptr; // Crucial: "steal" the resource and nullify source
        other.length = 0;
    }

    // 6. Move Assignment Operator (C++11)
    MyString& operator=(MyString&& other) noexcept {
        std::cout << "Move Assignment Operator called for: " << (other.data ? other.data : "nullptr") << std::endl;
        if (this == &other) { // Self-assignment check for move
            return *this;
        }

        delete[] data; // Release current resource

        data = other.data;    // Steal resource
        length = other.length;

        other.data = nullptr; // Nullify source
        other.length = 0;

        return *this;
    }

    // 7. Destructor
    ~MyString() {
        std::cout << "Destructor called for: " << (data ? data : "nullptr") << std::endl;
        delete[] data; // Release dynamically allocated memory
    }

    // Accessor
    const char* c_str() const {
        return data ? data : "";
    }

    size_t size() const {
        return length;
    }

    // Rule of Zero/Three/Five: If you define any of the 'Big Five' (Destructor, Copy Constructor,
    // Copy Assignment, Move Constructor, Move Assignment), you likely need to define all of them.
    // Or, ideally, use the "Rule of Zero" by encapsulating raw pointers in smart pointers,
    // letting the compiler generate correct Big Five.
};

// Example of a class that deletes its copy constructor and assignment operator
class NonCopyable {
public:
    NonCopyable() = default;
    NonCopyable(const NonCopyable&) = delete; // Prevent copying
    NonCopyable& operator=(const NonCopyable&) = delete; // Prevent copy assignment
    // If you delete copy operations, you might also need to explicitly default move operations
    NonCopyable(NonCopyable&&) = default;
    NonCopyable& operator=(NonCopyable&&) = default;
};

int main() {
    MyString s1("Hello"); // Parameterized Constructor
    MyString s2 = s1;     // Copy Constructor
    MyString s3;          // Default Constructor
    s3 = s1;              // Copy Assignment Operator

    MyString s4 = MyString("World"); // Parameterized, then potentially Move Constructor (copy elision might optimize this away)
    s3 = MyString("C++");           // Parameterized, then Move Assignment Operator

    std::cout << "s1: " << s1.c_str() << std::endl;
    std::cout << "s2: " << s2.c_str() << std::endl;
    std::cout << "s3: " << s3.c_str() << std::endl;
    std::cout << "s4: " << s4.c_str() << std::endl;

    // Example of move semantics with std::vector
    std::cout << "\n--- Vector Push Back ---" << std::endl;
    std::vector<MyString> myStrings;
    myStrings.push_back(MyString("Alpha")); // Parameterized + Move Constructor (or copy elision)
    myStrings.push_back(s1);                // Copy Constructor

    std::cout << "\n--- Creating MyString from int (Explicit) ---" << std::endl;
    MyString s_num(123); // OK, explicit call
    // MyString s_num_implicit = 456; // ERROR: Will not compile if MyString(int) is explicit

    // NonCopyable nc1;
    // NonCopyable nc2 = nc1; // ERROR: call to deleted copy constructor
    // nc1 = nc2;             // ERROR: call to deleted copy assignment operator

    return 0; // Destructors called in reverse order of creation
}
