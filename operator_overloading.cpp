#include <iostream>

class Point {
private:
    double x;
    double y;

public:
    Point(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}

    // 1. Binary Operator Overloading (e.g., +)
    // Non-member function for symmetry (e.g., allowing double + Point)
    // If it needs access to private members, it can be a friend function.
    friend Point operator+(const Point& p1, const Point& p2);

    // 2. Unary Operator Overloading (e.g., - as negation)
    Point operator-() const {
        return Point(-x, -y);
    }

    // 3. Comparison Operator Overloading (e.g., ==)
    bool operator==(const Point& other) const {
        return (x == other.x && y == other.y);
    }

    bool operator!=(const Point& other) const {
        return !(*this == other); // Reuse operator==
    }

    // 4. Stream Insertion Operator Overloading (e.g., << for output)
    // Must be a non-member function, often a friend.
    friend std::ostream& operator<<(std::ostream& os, const Point& p);

    // 5. Increment/Decrement Operators (Prefix and Postfix)
    // Prefix: ++p (returns a reference)
    Point& operator++() {
        ++x;
        ++y;
        return *this;
    }

    // Postfix: p++ (int dummy parameter differentiates it, returns a copy)
    Point operator++(int) {
        Point temp = *this; // Save current state
        ++(*this);          // Increment actual object (using prefix operator)
        return temp;        // Return saved state
    }

    // Accessors (optional, but good for demonstrating values)
    double getX() const { return x; }
    double getY() const { return y; }
};

// Definition of friend functions outside the class
Point operator+(const Point& p1, const Point& p2) {
    return Point(p1.x + p2.x, p1.y + p2.y);
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}


int main() {
    Point p1(1.0, 2.0);
    Point p2(3.0, 4.0);

    // Using overloaded + operator
    Point p3 = p1 + p2;
    std::cout << "p1: " << p1 << std::endl; // Uses overloaded <<
    std::cout << "p2: " << p2 << std::endl;
    std::cout << "p1 + p2 = " << p3 << std::endl;

    // Using overloaded unary - operator
    Point p4 = -p1;
    std::cout << "-p1 = " << p4 << std::endl;

    // Using overloaded == operator
    Point p5(1.0, 2.0);
    std::cout << "p1 == p5: " << (p1 == p5 ? "True" : "False") << std::endl;
    std::cout << "p1 == p2: " << (p1 == p2 ? "True" : "False") << std::endl;

    // Using overloaded prefix ++
    Point p6(10.0, 20.0);
    std::cout << "Original p6: " << p6 << std::endl;
    std::cout << "++p6: " << ++p6 << std::endl; // Increments p6, then prints the incremented p6
    std::cout << "p6 after prefix: " << p6 << std::endl;

    // Using overloaded postfix ++
    Point p7(30.0, 40.0);
    std::cout << "Original p7: " << p7 << std::endl;
    std::cout << "p7++: " << p7++ << std::endl; // Prints p7, then increments p7
    std::cout << "p7 after postfix: " << p7 << std::endl;

    return 0;
}
