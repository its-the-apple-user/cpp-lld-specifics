#include <iostream>
#include <fstream> // For file I/O
#include <mutex>   // For std::mutex, std::lock_guard

// Custom RAII class for file handling
class FileHandler {
private:
    std::ofstream file;
    std::string filename;

public:
    // Constructor: Acquires the resource (opens the file)
    FileHandler(const std::string& fname) : filename(fname) {
        file.open(filename);
        if (!file.is_open()) {
            // In a real application, you'd throw an exception or handle this more robustly
            std::cerr << "Error: Could not open file " << filename << std::endl;
        } else {
            std::cout << "File '" << filename << "' opened successfully." << std::endl;
        }
    }

    // Destructor: Releases the resource (closes the file)
    ~FileHandler() {
        if (file.is_open()) {
            file.close();
            std::cout << "File '" << filename << "' closed successfully." << std::endl;
        }
    }

    // Method to use the resource
    void write(const std::string& data) {
        if (file.is_open()) {
            file << data << std::endl;
            std::cout << "Wrote '" << data << "' to file." << std::endl;
        } else {
            std::cerr << "Error: File not open for writing." << std::endl;
        }
    }

    // Delete copy and move constructors/assignments to prevent multiple owners
    // and ensure proper resource management for this specific class.
    // std::ofstream is not copyable, so this would be implicitly deleted anyway.
    FileHandler(const FileHandler&) = delete;
    FileHandler& operator=(const FileHandler&) = delete;
    FileHandler(FileHandler&&) = delete;
    FileHandler& operator=(FileHandler&&) = delete;
};

// Example using std::lock_guard (RAII for mutexes)
std::mutex mtx; // Global mutex for demonstration

void protected_function(int id) {
    // std::lock_guard automatically locks the mutex in its constructor
    // and unlocks it in its destructor (when it goes out of scope).
    std::lock_guard<std::mutex> lock(mtx);
    // Even if an exception is thrown here, the mutex will be unlocked.
    std::cout << "Thread " << id << " entered critical section." << std::endl;
    // Simulate some work
    for (int i = 0; i < 100000; ++i);
    std::cout << "Thread " << id << " exited critical section." << std::endl;
}

int main() {
    std::cout << "--- RAII for File Handling ---" << std::endl;
    { // Create a scope to demonstrate FileHandler's lifetime
        FileHandler logFile("app_log.txt");
        logFile.write("Application started.");
        logFile.write("Performing some operation.");
        // If an exception were thrown here, the destructor would still be called.
    } // logFile goes out of scope, destructor called, file is closed.
    std::cout << "File handler object out of scope, file should be closed." << std::endl;

    std::cout << "\n--- RAII for Mutex Locking (std::lock_guard) ---" << std::endl;
    // In a real multi-threaded app, you'd use std::thread here.
    // For simplicity, we just call the function.
    protected_function(1);
    protected_function(2);

    return 0;
}
