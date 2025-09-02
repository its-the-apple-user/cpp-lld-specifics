#include <iostream>
#include <stdexcept> // For standard exception types like std::runtime_error, std::invalid_argument
#include <string>
#include <vector>
#include <mutex> // For std::mutex, std::lock_guard

// Custom exception class
class CustomError : public std::runtime_error {
public:
    CustomError(const std::string& msg) : std::runtime_error(msg) {}
};

// Function that might throw an exception
double divide(double numerator, double denominator) {
    if (denominator == 0) {
        throw std::invalid_argument("Division by zero is not allowed.");
    }
    return numerator / denominator;
}

// Function demonstrating resource management with RAII and exceptions
void processFile(const std::string& filename) {
    std::cout << "\nAttempting to process file: " << filename << std::endl;
    // Simulate a resource that needs cleanup
    class FileLocker {
    private:
        std::string fname;
    public:
        FileLocker(const std::string& n) : fname(n) {
            std::cout << "File '" << fname << "' locked for processing." << std::endl;
        }
        ~FileLocker() {
            std::cout << "File '" << fname << "' unlocked." << std::endl;
        }
    };

    FileLocker locker(filename); // Resource acquired via RAII

    // Simulate an error condition
    if (filename == "error_file.txt") {
        throw CustomError("Failed to read data from " + filename);
    }

    // Simulate another potential error
    if (filename == "corrupt_file.txt") {
        throw std::runtime_error("Corrupt data found in " + filename);
    }

    std::cout << "Successfully processed file: " << filename << std::endl;
} // locker's destructor will be called here, even if an exception was thrown above.

// Function with noexcept guarantee
void safeFunction() noexcept {
    try {
        // This part might potentially throw, but it's caught internally
        throw std::runtime_error("Internal error in safeFunction");
    } catch (const std::runtime_error& e) {
        std::cerr << "Caught internal error in safeFunction: " << e.what() << std::endl;
        // The function still guarantees no external exception is thrown
    }
}

int main() {
    // --- Basic Exception Handling ---
    try {
        double result = divide(10.0, 2.0);
        std::cout << "10 / 2 = " << result << std::endl;

        result = divide(5.0, 0.0); // This will throw
        std::cout << "This line will not be executed." << std::endl;
    } catch (const std::invalid_argument& e) {
        std::cerr << "Caught an invalid_argument exception: " << e.what() << std::endl;
    } catch (const std::exception& e) { // Catch-all for other std exceptions
        std::cerr << "Caught a general std::exception: " << e.what() << std::endl;
    } catch (...) { // Catch-all for any other type of exception (e.g., C-style exceptions)
        std::cerr << "Caught an unknown exception." << std::endl;
    }

    // --- Exception Handling with RAII ---
    std::cout << "\n--- RAII and Exceptions ---" << std::endl;
    try {
        processFile("data.txt");
    } catch (const std::exception& e) {
        std::cerr << "Main caught exception during file processing: " << e.what() << std::endl;
    }

    try {
        processFile("error_file.txt");
    } catch (const std::exception& e) {
        std::cerr << "Main caught exception during file processing: " << e.what() << std::endl;
    }

    try {
        processFile("corrupt_file.txt");
    } catch (const std::exception& e) {
        std::cerr << "Main caught exception during file processing: " << e.what() << std::endl;
    }

    // --- noexcept example ---
    std::cout << "\n--- noexcept Example ---" << std::endl;
    safeFunction();

    std::cout << "\nProgram continues after exception handling." << std::endl;

    return 0;
}
