#include <iostream>
#include <vector>
#include <memory> // For std::unique_ptr

// Base class (often an Abstract Base Class for pure polymorphism)
class Shape {
public:
    // Pure virtual function makes Shape an Abstract Base Class.
    // It cannot be instantiated directly; derived classes MUST implement this.
    virtual double getArea() const = 0;

    // Virtual function with a default implementation
    virtual void draw() const {
        std::cout << "Drawing a generic shape." << std::endl;
    }

    // Crucial for proper cleanup in polymorphic hierarchies
    virtual ~Shape() {
        std::cout << "Shape destructor called." << std::endl;
    }
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r) : radius(r) {}
    double getArea() const override {
        return 3.14159 * radius * radius;
    }
    void draw() const override {
        std::cout << "Drawing a Circle with radius " << radius << std::endl;
    }
    ~Circle() override {
        std::cout << "Circle destructor called." << std::endl;
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double getArea() const override {
        return width * height;
    }
    void draw() const override {
        std::cout << "Drawing a Rectangle with width " << width << " and height " << height << std::endl;
    }
    ~Rectangle() override {
        std::cout << "Rectangle destructor called." << std::endl;
    }
};

// Example of a function that uses polymorphism
void processShape(const Shape* s) {
    std::cout << "Processing shape: ";
    s->draw(); // Dynamic dispatch: calls the appropriate draw() based on actual object type
    std::cout << "Area: " << s->getArea() << std::endl;
}

int main() {
    // Shape s; // ERROR: Cannot instantiate abstract class 'Shape'

    Circle c(5.0);
    Rectangle r(4.0, 6.0);

    // Using base class pointers/references to achieve polymorphism
    Shape* s1 = &c;
    Shape* s2 = &r;

    s1->draw(); // Calls Circle::draw()
    std::cout << "Area: " << s1->getArea() << std::endl;

    s2->draw(); // Calls Rectangle::draw()
    std::cout << "Area: " << s2->getArea() << std::endl;

    std::cout << "\n--- Using polymorphic function ---" << std::endl;
    processShape(&c);
    processShape(&r);

    std::cout << "\n--- Storing different shapes in a collection ---" << std::endl;
    // Using smart pointers for automatic memory management with polymorphism
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(7.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 8.0));
    shapes.push_back(std::make_unique<Circle>(2.5));

    for (const auto& shape_ptr : shapes) {
        shape_ptr->draw();
        std::cout << "  Calculated Area: " << shape_ptr->getArea() << std::endl;
    }
    // When shapes vector goes out of scope, unique_ptrs will delete the objects,
    // and due to virtual destructors, proper derived class destructors will be called.

    return 0;
}
