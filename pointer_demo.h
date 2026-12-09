#pragma once

#include <iostream>
#include <memory>
#include <vector>
#include <string>

// --- Struct Definitions for Pointer-to-Struct Demonstration ---

/**
 * @struct Point
 * @brief Represents a 2D coordinate point.
 * Used to demonstrate pointers to simple structs.
 */
struct Point {
    int x;
    int y;
};

/**
 * @struct Node
 * @brief Represents a node in a simple linked list.
 * Used to demonstrate self-referential structures and dynamic allocation with pointers.
 */
struct Node {
    int data;
    Node* next; // Pointer to the next Node in the list
};

/**
 * @struct ComplexData
 * @brief A structure containing multiple types of data, including a raw pointer.
 * Used to demonstrate pointer members and the difference between shallow and deep copies (though not implemented here).
 */
struct ComplexData {
    int id;
    std::string name;
    int* value_ptr; // A raw pointer member
};

// --- Class Definition for Smart Pointer Demonstration ---

/**
 * @class ResourceHolder
 * @brief A class that manages a simple resource (an integer) and clearly shows
 * when it is constructed and destructed. This is crucial for understanding
 * smart pointer ownership.
 */
class ResourceHolder {
public:
    int* m_data;
    static int s_instance_count;

    /**
     * @brief Constructor that allocates an integer resource.
     * @param value The initial value of the resource.
     */
    ResourceHolder(int value) {
        m_data = new int(value);
        s_instance_count++;
        std::cout << "[ResourceHolder] Instance " << s_instance_count
                  << " created, holding value: " << *m_data << " (Address: " << m_data << ")\n";
    }

    /**
     * @brief Destructor that releases the allocated resource.
     * Crucial for showing automatic cleanup by smart pointers.
     */
    ~ResourceHolder() {
        if (m_data) {
            std::cout << "[ResourceHolder] Destructing instance, deleting value: " << *m_data
                      << " (Address: " << m_data << ")\n";
            delete m_data;
            m_data = nullptr;
        }
        s_instance_count--;
    }

    // Explicitly delete copy constructor and assignment operator to make it movable only (for unique_ptr demo)
    ResourceHolder(const ResourceHolder&) = delete;
    ResourceHolder& operator=(const ResourceHolder&) = delete;

    /**
     * @brief Move Constructor. Required for unique_ptr demonstration.
     */
    ResourceHolder(ResourceHolder&& other) noexcept : m_data(other.m_data) {
        other.m_data = nullptr; // Crucial: Steal the resource and null out the source
        std::cout << "[ResourceHolder] Move Constructed.\n";
    }

    /**
     * @brief Move Assignment Operator.
     */
    ResourceHolder& operator=(ResourceHolder&& other) noexcept {
        if (this != &other) {
            delete m_data; // Release current resource if any
            m_data = other.m_data;
            other.m_data = nullptr;
            std::cout << "[ResourceHolder] Move Assigned.\n";
        }
        return *this;
    }

    /**
     * @brief Getter for the managed data.
     */
    int getData() const {
        return *m_data;
    }
};

// Define the static member outside the class definition
int ResourceHolder::s_instance_count = 0;


// --- Function Pointer Type Definition ---

/**
 * @typedef MathOperation
 * @brief Defines a type for a function pointer that takes two integers and returns an integer.
 * Used for demonstrating callback mechanisms.
 */
using MathOperation = int(*)(int, int);

// --- Function Prototypes for Demonstrations ---

void basic_raw_pointer_demonstration();
void pointer_arithmetic_and_arrays_demo();
void dynamic_memory_management_demo();
void pointers_to_structs_and_classes_demo();
void unique_pointer_demo();
void shared_and_weak_pointer_demo();
void function_pointer_and_callback_demo();

// Helper functions for function pointer demo
int add(int a, int b);
int subtract(int a, int b);
int perform_operation(int x, int y, MathOperation op);

// Helper function for linked list demo
void append_node(Node** head_ref, int new_data);
void print_list(Node* node);
void delete_list(Node** head_ref);

// Helper function to safely pause the console
void pause_and_clear();

// --- End of PointerDemonstrator.h --- 
