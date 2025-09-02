#include <iostream>
#include <string>

class Point {
private:
    double x;
    double y;
    // mutable int cache_value; // Can be modified even in a const method

public:
    Point(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}

    // 1. const member function: Promises not to modify the object's state.
    // Can be called on both const and non-const objects.
    double getX() const {
        // x = 10.0; // ERROR: assignment of member 'Point::x' in read-only object
        return x;
    }

    double getY() const {
        return y;
    }

    // Non-const member function: Can modify the object's state.
    // Can only be called on non-const objects.
    void setX(double newX) {
        x = newX;
    }

    // Returning a const reference: prevents modification of the returned member
    const double& getConstXRef() const {
        return x;
    }

    // Overloaded function: one const, one non-const
    // Compiler chooses based on object constness
    void printStatus() {
        std::cout << "Non-const printStatus: Point is mutable." << std::endl;
    }

    void printStatus() const {
        std::cout << "Const printStatus: Point is immutable for this call." << std::endl;
    }

    // Example with mutable keyword:
    // void recalculateCache() const {
    //     // This function is const, but it can modify 'cache_value'
    //     cache_value = static_cast<int>(x + y);
    //     std::cout << "Cache recalculated in const method: " << cache_value << std::endl;
    // }
};

// 2. const parameter: The function promises not to modify the passed object.
void printPointInfo(const Point& p) {
    std::cout << "Point Info: (" << p.getX() << ", " << p.getY() << ")" << std::endl;
    // p.setX(100.0); // ERROR: passing 'const Point' as 'this' argument discards qualifiers
}

// 3. const return value: Prevents modification of the returned value.
const std::string getAppName() {
    return "MyApplication v1.0";
}

int main() {
    Point p1(1.0, 2.0); // Non-const object
    p1.setX(5.0);       // OK: p1 is non-const
    std::cout << "p1.getX(): " << p1.getX() << std::endl;
    p1.printStatus();   // Calls non-const version

    const Point p2(10.0, 20.0); // Const object
    std::cout << "p2.getX(): " << p2.getX() << std::endl;
    // p2.setX(15.0); // ERROR: p2 is const, cannot call non-const method
    p2.printStatus();   // Calls const version

    printPointInfo(p1); // Pass non-const object to const reference parameter
    printPointInfo(p2); // Pass const object to const reference parameter

    const std::string appName = getAppName();
    // appName[0] = 'X'; // ERROR: assignment of read-only location 'appName.std::basic_string<char>::operator[](0)'
    std::cout << "App Name: " << appName << std::endl;

    // Demonstrating const reference return
    const double& x_ref = p2.getConstXRef();
    // x_ref = 99.0; // ERROR: assignment of read-only reference 'x_ref'

    return 0;
}
