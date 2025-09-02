#include <iostream>
#include <string>

// Base Class
class Vehicle {
protected: // Accessible by derived classes, but not directly from outside
    std::string make;
    std::string model;
    int year;

public:
    Vehicle(const std::string& mk, const std::string& md, int yr)
        : make(mk), model(md), year(yr) {}

    void displayInfo() const {
        std::cout << "Year: " << year << ", Make: " << make << ", Model: " << model << std::endl;
    }

    // A virtual function allows derived classes to provide their own implementation
    virtual void startEngine() const {
        std::cout << "Vehicle engine starting..." << std::endl;
    }

    // Virtual destructor is crucial for proper cleanup in polymorphic hierarchies
    virtual ~Vehicle() {
        std::cout << "Vehicle destructor called." << std::endl;
    }
};

// Derived Class (Public Inheritance)
class Car : public Vehicle {
private:
    int numberOfDoors;

public:
    Car(const std::string& mk, const std::string& md, int yr, int doors)
        : Vehicle(mk, md, yr), numberOfDoors(doors) {}

    // Using 'override' keyword (C++11) for clarity and compile-time checking
    // It indicates that this function is intended to override a virtual function in the base class.
    void startEngine() const override {
        std::cout << "Car engine starting with a VROOM!" << std::endl;
    }

    void displayCarDetails() const {
        displayInfo(); // Accessing base class public method
        std::cout << "Number of Doors: " << numberOfDoors << std::endl;
    }

    ~Car() override { // Override destructor as well
        std::cout << "Car destructor called." << std::endl;
    }
};

// Another Derived Class
class ElectricCar final : public Car { // 'final' prevents further inheritance from ElectricCar
private:
    int batteryCapacityKWh;

public:
    ElectricCar(const std::string& mk, const std::string& md, int yr, int doors, int capacity)
        : Car(mk, md, yr, doors), batteryCapacityKWh(capacity) {}

    void chargeBattery() const {
        std::cout << "Charging electric car battery (Capacity: " << batteryCapacityKWh << " kWh)." << std::endl;
    }

    // Overriding startEngine again, specific to ElectricCar
    void startEngine() const override {
        std::cout << "Electric car silently powering on..." << std::endl;
    }

    ~ElectricCar() override {
        std::cout << "ElectricCar destructor called." << std::endl;
    }
};

// Example of composition vs. inheritance:
// A car HAS-A Engine, it IS-A Vehicle.
class Engine {
public:
    void start() { std::cout << "Engine starting..." << std::endl; }
};

class SportsCar { // Using composition
private:
    std::string make;
    Engine engine; // SportsCar HAS-A Engine
public:
    SportsCar(const std::string& mk) : make(mk) {}
    void start() {
        std::cout << make << " Sports Car: ";
        engine.start();
    }
};


int main() {
    Vehicle genericVehicle("Generic", "ModelX", 2020);
    genericVehicle.displayInfo();
    genericVehicle.startEngine();
    std::cout << "---" << std::endl;

    Car myCar("Toyota", "Camry", 2022, 4);
    myCar.displayInfo(); // Inherited
    myCar.displayCarDetails(); // Specific to Car
    myCar.startEngine(); // Overridden
    std::cout << "---" << std::endl;

    ElectricCar tesla("Tesla", "Model 3", 2023, 4, 75);
    tesla.displayInfo();
    tesla.displayCarDetails();
    tesla.chargeBattery();
    tesla.startEngine(); // Overridden again
    std::cout << "---" << std::endl;

    // Polymorphism in action (see next section for more detail)
    Vehicle* v_ptr1 = &myCar;
    v_ptr1->startEngine(); // Calls Car's startEngine due to 'virtual' and 'override'

    Vehicle* v_ptr2 = &tesla;
    v_ptr2->startEngine(); // Calls ElectricCar's startEngine

    // When to prefer Composition over Inheritance?
    // If a class needs the functionality of another class but doesn't share an "is-a" relationship,
    // composition is generally preferred. For example, a Car HAS-A Engine, it's not an Engine.
    SportsCar ferrari("Ferrari");
    ferrari.start();

    // Demonstrating proper polymorphic cleanup with virtual destructors
    std::cout << "\n--- Demonstrating virtual destructors ---" << std::endl;
    Vehicle* dynamicCar = new Car("Honda", "Civic", 2021, 4);
    delete dynamicCar; // Calls Car destructor, then Vehicle destructor

    std::cout << "\n--- Without virtual destructor (example of potential issue) ---" << std::endl;
    class BaseNoVirtualDtor { public: ~BaseNoVirtualDtor() { std::cout << "BaseNoVirtualDtor dtor\n"; } };
    class DerivedNoVirtualDtor : public BaseNoVirtualDtor { public: ~DerivedNoVirtualDtor() { std::cout << "DerivedNoVirtualDtor dtor\n"; } };
    BaseNoVirtualDtor* ptr = new DerivedNoVirtualDtor();
    delete ptr; // Only BaseNoVirtualDtor dtor is called, DerivedNoVirtualDtor dtor is NOT called (memory leak/resource leak potential)

    return 0;
}
