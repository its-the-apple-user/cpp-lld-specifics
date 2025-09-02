#include <iostream>
#include <memory> // For std::unique_ptr, std::shared_ptr, std::weak_ptr
#include <vector>
#include <string>

class Resource {
private:
    std::string name;
public:
    Resource(const std::string& n) : name(n) {
        std::cout << "Resource " << name << " created." << std::endl;
    }
    void doSomething() const {
        std::cout << "Resource " << name << " is doing something." << std::endl;
    }
    ~Resource() {
        std::cout << "Resource " << name << " destroyed." << std::endl;
    }
};

// --- std::unique_ptr ---
void uniquePtrExample() {
    std::cout << "\n--- std::unique_ptr Example ---" << std::endl;
    // Creation
    std::unique_ptr<Resource> res1 = std::make_unique<Resource>("Unique1");
    res1->doSomething();

    // Ownership transfer (move semantics)
    std::unique_ptr<Resource> res2 = std::move(res1); // res1 is now null
    if (res1) {
        std::cout << "res1 still points to something." << std::endl;
    } else {
        std::cout << "res1 is null after move." << std::endl;
    }
    res2->doSomething();

    // Cannot copy unique_ptr
    // std::unique_ptr<Resource> res3 = res2; // ERROR: call to deleted copy constructor

    // Raw pointer access (use with caution)
    Resource* rawRes = res2.get();
    if (rawRes) {
        rawRes->doSomething();
    }

    // When res2 goes out of scope, "Unique1" is destroyed.
    std::cout << "End of unique_ptr example function." << std::endl;
}

// --- std::shared_ptr ---
void sharedPtrExample() {
    std::cout << "\n--- std::shared_ptr Example ---" << std::endl;
    std::shared_ptr<Resource> shared1 = std::make_shared<Resource>("Shared1");
    std::cout << "Shared1 reference count: " << shared1.use_count() << std::endl; // 1

    std::shared_ptr<Resource> shared2 = shared1; // Copying, increases ref count
    std::cout << "Shared1 reference count: " << shared1.use_count() << std::endl; // 2
    std::cout << "Shared2 reference count: " << shared2.use_count() << std::endl; // 2

    {
        std::shared_ptr<Resource> shared3 = shared1; // Another copy
        std::cout << "Shared1 reference count: " << shared1.use_count() << std::endl; // 3
        shared3->doSomething();
    } // shared3 goes out of scope, reference count decreases to 2

    std::cout << "Shared1 reference count after shared3 scope: " << shared1.use_count() << std::endl; // 2

    shared1.reset(); // Decrement ref count and potentially release resource
    std::cout << "Shared1 reference count after reset: " << (shared1 ? shared1.use_count() : 0) << std::endl; // 0
    // "Shared1" is still alive because shared2 still points to it.

    // When shared2 goes out of scope, "Shared1" is finally destroyed.
    std::cout << "End of shared_ptr example function." << std::endl;
}

// --- std::weak_ptr (to break circular dependencies) ---
class Node {
public:
    std::string name;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev; // Use weak_ptr to avoid circular dependency

    Node(const std::string& n) : name(n) {
        std::cout << "Node " << name << " created." << std::endl;
    }
    ~Node() {
        std::cout << "Node " << name << " destroyed." << std::endl;
    }
};

void weakPtrExample() {
    std::cout << "\n--- std::weak_ptr Example ---" << std::endl;

    std::shared_ptr<Node> nodeA = std::make_shared<Node>("A");
    std::shared_ptr<Node> nodeB = std::make_shared<Node>("B");

    // Create a circular dependency with shared_ptr (BAD!)
    // nodeA->next = nodeB;
    // nodeB->next = nodeA; // This would cause a memory leak: A and B would never be destroyed

    // Correct way using weak_ptr for back-references
    nodeA->next = nodeB;
    nodeB->prev = nodeA; // nodeB's 'prev' does not increase nodeA's ref count

    std::cout << "Node A use count: " << nodeA.use_count() << std::endl; // 1 (nodeA itself) + 1 (nodeB->next) = 2
    std::cout << "Node B use count: " << nodeB.use_count() << std::endl; // 1 (nodeB itself) + 1 (nodeA->next) = 2

    // To access the resource via weak_ptr, you must lock it
    if (std::shared_ptr<Node> lockedNodeA = nodeB->prev.lock()) {
        std::cout << "Node B's previous node is: " << lockedNodeA->name << std::endl;
    } else {
        std::cout << "Node B's previous node is no longer valid." << std::endl;
    }

    // When nodeA and nodeB go out of scope, they will be properly destroyed
    // because no circular shared_ptr references exist.
    std::cout << "End of weak_ptr example function." << std::endl;
}

int main() {
    uniquePtrExample();
    sharedPtrExample();
    weakPtrExample();

    std::cout << "\nProgram finished." << std::endl;
    return 0;
}
