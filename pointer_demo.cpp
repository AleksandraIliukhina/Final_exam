#include "PointerDemonstrator.h"
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <thread>

// Global counter for memory management simulation
static int s_dynamic_allocations = 0;

// =========================================================================================
// SECTION 1: BASIC RAW POINTERS DEMONSTRATION
// =========================================================================================

/**
 * @brief Demonstrates the fundamental concepts of raw pointers: declaration,
 * initialization, the address-of operator (&), and the dereference operator (*).
 */
void basic_raw_pointer_demonstration() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 1: BASIC RAW POINTERS AND ADDRESSES\n";
    std::cout << "========================================================================================\n";

    // 1. Declaration and Initialization
    int integer_data = 42;
    int another_integer = 99;

    // Declare a raw pointer to an integer. It is uninitialized and dangerous at this point.
    int* raw_ptr_a = nullptr;

    // Use the Address-Of operator (&) to initialize the pointer with the memory address of integer_data.
    raw_ptr_a = &integer_data;

    std::cout << "1. Initialization and Addresses:\n";
    std::cout << "   - Value of integer_data: " << integer_data << "\n";
    std::cout << "   - Address of integer_data (&integer_data): " << raw_ptr_a << "\n";
    std::cout << "   - Address of the pointer itself (&raw_ptr_a): " << &raw_ptr_a << "\n";

    pause_and_clear();

    // 2. Dereferencing
    // The Dereference operator (*) retrieves the value stored at the memory address held by the pointer.
    std::cout << "2. Dereferencing and Value Access:\n";
    std::cout << "   - Value retrieved by dereferencing (*raw_ptr_a): " << *raw_ptr_a << "\n";

    // 3. Modifying data via the pointer (a powerful and sometimes dangerous feature)
    *raw_ptr_a = 500; // Change the value at the address stored in raw_ptr_a

    std::cout << "3. Value Modification via Pointer:\n";
    std::cout << "   - Changed value of *raw_ptr_a to 500.\n";
    std::cout << "   - New value of integer_data (checked directly): " << integer_data << "\n";

    pause_and_clear();

    // 4. Pointer reassignment
    // A pointer can be made to point to a different variable.
    int* raw_ptr_b = raw_ptr_a; // raw_ptr_b now points to integer_data (value 500)
    raw_ptr_a = &another_integer; // raw_ptr_a now points to another_integer (value 99)

    std::cout << "4. Pointer Reassignment:\n";
    std::cout << "   - raw_ptr_b points to address: " << raw_ptr_b << " (Value: " << *raw_ptr_b << ")\n";
    std::cout << "   - raw_ptr_a points to address: " << raw_ptr_a << " (Value: " << *raw_ptr_a << ")\n";
    std::cout << "   - Notice how raw_ptr_a now points to another_integer (Address: " << &another_integer << ")\n";

    pause_and_clear();

    // 5. Void pointers (Generic Pointers)
    // A void pointer can hold the address of any data type, but cannot be dereferenced directly.
    void* generic_ptr = &integer_data;
    std::cout << "5. Void Pointers (Generic):\n";
    std::cout << "   - Address held by void pointer: " << generic_ptr << "\n";
    // To use it, we MUST cast it back to the original type.
    std::cout << "   - Value after casting back: " << *static_cast<int*>(generic_ptr) << "\n";

    std::cout << "\nRaw pointer demonstration complete.\n";
}

// =========================================================================================
// SECTION 2: POINTER ARITHMETIC AND ARRAYS
// =========================================================================================

/**
 * @brief Demonstrates how pointers and arrays are intrinsically linked in C++
 * and showcases the use of pointer arithmetic.
 */
void pointer_arithmetic_and_arrays_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 2: POINTER ARITHMETIC AND ARRAYS\n";
    std::cout << "========================================================================================\n";

    // A. Pointers as Array Names (Array Decay)
    int data_array[5] = {10, 20, 30, 40, 50};
    // In C++, the name of an array often "decays" into a pointer to its first element.
    int* array_ptr = data_array;

    std::cout << "A. Array Decay and Base Address:\n";
    std::cout << "   - Array name 'data_array' address: " << data_array << "\n";
    std::cout << "   - Pointer 'array_ptr' value (should be same): " << array_ptr << "\n";
    std::cout << "   - First element value: " << *array_ptr << " (or data_array[0])\n";
    std::cout << "   - Size of int: " << sizeof(int) << " bytes.\n";

    pause_and_clear();

    // B. Pointer Arithmetic
    std::cout << "B. Pointer Arithmetic Demonstration:\n";
    for (int i = 0; i < 5; ++i) {
        // Incrementing a pointer moves it by the size of the data type it points to (here, sizeof(int)=4 bytes).
        std::cout << "   - Element " << i << ":\n";
        std::cout << "     - Address: " << (array_ptr + i) << "\n"; // Address calculation
        std::cout << "     - Value:   " << *(array_ptr + i) << "\n"; // Dereference at calculated address
    }

    // Demonstrating the equivalence of array notation and pointer notation
    std::cout << "\n   - data_array[3] is equivalent to *(array_ptr + 3):\n";
    std::cout << "     - Array notation: " << data_array[3] << "\n";
    std::cout << "     - Pointer notation: " << *(array_ptr + 3) << "\n";

    pause_and_clear();

    // C. Pointers to Character Arrays (C-style Strings)
    std::cout << "C. Pointers to C-style Strings:\n";
    const char* c_str = "Pointer Power!";
    // When cout prints a char*, it treats it as a string and prints characters until a null terminator ('\0').
    std::cout << "   - Output of const char* c_str: " << c_str << "\n";
    std::cout << "   - To print the address itself, we must cast it to void*:\n";
    std::cout << "   - Address of c_str: " << static_cast<const void*>(c_str) << "\n";

    pause_and_clear();

    // D. Pointers to Pointers (Double Pointers)
    std::cout << "D. Pointers to Pointers (Double Pointers - int**):\n";
    int value = 1000;
    int* ptr = &value;
    int** ptr_to_ptr = &ptr; // A pointer that holds the address of another pointer

    std::cout << "   - Value (1000): " << value << "\n";
    std::cout << "   - Address of value: " << ptr << "\n";
    std::cout << "   - Address of ptr: " << ptr_to_ptr << "\n";

    std::cout << "\n   - Single Dereference (*ptr_to_ptr) gives the value of ptr (the address of 'value'): " << *ptr_to_ptr << "\n";
    std::cout << "   - Double Dereference (**ptr_to_ptr) gives the value of 'value': " << **ptr_to_ptr << "\n";

    pause_and_clear();

    // E. Multidimensional Arrays (Simulated)
    std::cout << "E. Pointers and Multi-Dimensional Arrays:\n";
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};

    // A pointer to an array of 3 integers (int (*)[3])
    int (*row_ptr)[3] = matrix;
    std::cout << "   - Accessing matrix[1][2] (value 6):\n";
    std::cout << "     - Array Notation: " << matrix[1][2] << "\n";
    // Pointer arithmetic: *( *(row_ptr + row_index) + column_index )
    // (row_ptr + 1) moves to the start of the second row.
    // *(row_ptr + 1) dereferences that to get the address of the first element in that row.
    // *(row_ptr + 1) + 2 moves to the third element's address.
    std::cout << "     - Pointer Notation: " << *(*(row_ptr + 1) + 2) << "\n";
    std::cout << "\nPointer arithmetic demonstration complete.\n";
}

// =========================================================================================
// SECTION 3: DYNAMIC MEMORY MANAGEMENT (new/delete)
// =========================================================================================

/**
 * @brief Simulates a memory leak by dynamically allocating memory without
 * releasing it, and then demonstrates correct usage of new and delete.
 */
void dynamic_memory_management_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 3: DYNAMIC MEMORY MANAGEMENT (RAW new/delete)\n";
    std::cout << "========================================================================================\n";

    // A. Dynamic Allocation for a Single Variable
    std::cout << "A. Allocation for a single integer (new int):\n";
    int* heap_int_ptr = new int(1234);
    s_dynamic_allocations++;
    std::cout << "   - Allocated address: " << heap_int_ptr << "\n";
    std::cout << "   - Value: " << *heap_int_ptr << "\n";

    // Release the memory block using delete
    delete heap_int_ptr;
    s_dynamic_allocations--;
    heap_int_ptr = nullptr; // Good practice: set pointer to nullptr after deletion
    std::cout << "   - Memory released with 'delete'. Pointer set to nullptr.\n";

    pause_and_clear();

    // B. Dynamic Allocation for an Array
    const size_t array_size = 10;
    std::cout << "B. Allocation for an array of " << array_size << " integers (new int[" << array_size << "]):\n";
    int* heap_array_ptr = new int[array_size];
    s_dynamic_allocations++;

    // Initialize the array elements
    for (size_t i = 0; i < array_size; ++i) {
        heap_array_ptr[i] = static_cast<int>(i * 100);
    }

    std::cout << "   - First element value: " << heap_array_ptr[0] << "\n";
    std::cout << "   - Fifth element value (using pointer arithmetic): " << *(heap_array_ptr + 4) << "\n";

    // Release the memory block using delete[] (MUST be used for arrays)
    delete[] heap_array_ptr; // Using just 'delete' here would be undefined behavior/bad practice
    s_dynamic_allocations--;
    heap_array_ptr = nullptr;
    std::cout << "   - Array memory released with 'delete[]'.\n";

    pause_and_clear();

    // C. Simulating a Memory Leak
    std::cout << "C. Simulation of a Memory Leak (DANGEROUS IN REAL CODE):\n";
    for (int i = 0; i < 3; ++i) {
        // Allocate memory, but do NOT delete it. The pointer will go out of scope,
        // making the allocated memory block inaccessible (leaked).
        int* leaky_ptr = new int(i + 1000);
        s_dynamic_allocations++;
        std::cout << "   - Leaked allocation #" << i + 1 << " at address: " << leaky_ptr << " (Value: " << *leaky_ptr << ")\n";
        // NO delete operation here!
    }
    std::cout << "   - Total simulated leaks in this block: 3.\n";
    std::cout << "   - **Note:** In a real program, these 3 blocks would remain allocated until the program terminates.\n";
    std::cout << "   - Current outstanding dynamic allocations (simulated): " << s_dynamic_allocations << "\n";
    std::cout << "   - This illustrates why raw pointers and manual memory management are error-prone.\n";
    
    // Reset the counter for next section, pretending we cleaned up
    s_dynamic_allocations -= 3;
    
    std::cout << "\nDynamic memory management demonstration complete.\n";
}

// =========================================================================================
// SECTION 4: POINTERS TO STRUCTS AND CLASSES
// =========================================================================================

/**
 * @brief Demonstrates using pointers to access members of structures and classes,
 * focusing on the member access operator (`->`).
 */
void pointers_to_structs_and_classes_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 4: POINTERS TO STRUCTS AND CLASSES (-> OPERATOR)\n";
    std::cout << "========================================================================================\n";

    // A. Pointer to a Struct
    Point p = {10, 20};
    Point* p_ptr = &p;

    std::cout << "A. Accessing Struct Members:\n";
    std::cout << "   - Struct 'p' data (direct access): (" << p.x << ", " << p.y << ")\n";

    // Accessing members via pointer: two equivalent ways
    // 1. Dereference first, then use dot operator: (*p_ptr).x
    int x_coord_a = (*p_ptr).x;
    // 2. Use the arrow (->) operator (preferred syntax): p_ptr->x
    int x_coord_b = p_ptr->x;

    std::cout << "   - Access via (*p_ptr).x: " << x_coord_a << "\n";
    std::cout << "   - Access via p_ptr->x: " << x_coord_b << "\n";

    // Modify data via pointer
    p_ptr->y = 50;
    std::cout << "   - New y value after p_ptr->y = 50: " << p.y << "\n";

    pause_and_clear();

    // B. Pointers in Linked Lists (Self-Referential Structs)
    std::cout << "B. Pointers in a Simple Linked List (Node Struct):\n";
    Node* head = nullptr; // Start with an empty list

    // Use a helper function to build the list
    append_node(&head, 100);
    append_node(&head, 200);
    append_node(&head, 300);

    // head is a pointer to the first Node
    std::cout << "   - Head node address: " << head << "\n";
    std::cout << "   - Head node data (head->data): " << head->data << "\n";

    // head->next is a pointer to the second Node
    std::cout << "   - Second node address: " << head->next << "\n";
    std::cout << "   - Second node data: " << head->next->data << "\n";

    std::cout << "   - Full list content:\n";
    print_list(head);

    // Clean up the dynamically allocated list
    delete_list(&head);
    std::cout << "   - Linked list memory released.\n";
    std::cout << "   - Head pointer is now: " << head << "\n";

    pause_and_clear();

    // C. Pointer to a Class Object (Dynamic Allocation)
    std::cout << "C. Pointer to a Dynamically Allocated Class Object:\n";
    ResourceHolder* rh_ptr = new ResourceHolder(777); // Dynamic allocation
    s_dynamic_allocations++;

    std::cout << "   - ResourceHolder data: " << rh_ptr->getData() << "\n";

    // Cleanup! Must use delete for manually allocated objects.
    delete rh_ptr;
    s_dynamic_allocations--;
    rh_ptr = nullptr;
    std::cout << "   - Object deleted using 'delete'. Destructor called.\n";

    std::cout << "\nPointers to structs and classes demonstration complete.\n";
}

// =========================================================================================
// SECTION 5: MODERN SMART POINTERS (unique_ptr, shared_ptr, weak_ptr)
// =========================================================================================

/**
 * @brief Demonstrates the exclusive ownership model of std::unique_ptr,
 * showing how it prevents memory leaks by automating cleanup.
 */
void unique_pointer_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 5A: UNIQUE POINTER (EXCLUSIVE OWNERSHIP)\n";
    std::cout << "========================================================================================\n";

    // A. Creation and Scoped Ownership
    std::cout << "A. Creation using std::make_unique (Recommended):\n";
    {
        // unique_ptr is defined in <memory> and manages the memory automatically.
        // When 'u_ptr_a' goes out of scope, the allocated ResourceHolder is automatically deleted.
        std::unique_ptr<ResourceHolder> u_ptr_a = std::make_unique<ResourceHolder>(101);
        std::cout << "   - u_ptr_a value: " << u_ptr_a->getData() << " (Address: " << u_ptr_a.get() << ")\n";
        std::cout << "   - Exiting scope block...\n";
    } // <- u_ptr_a goes out of scope here. The destructor is automatically called.
    std::cout << "   - ResourceHolder object for u_ptr_a has been safely destroyed.\n";

    pause_and_clear();

    // B. Ownership Transfer
    std::cout << "B. Exclusive Ownership and Transfer (std::move):\n";
    std::unique_ptr<ResourceHolder> original_owner = std::make_unique<ResourceHolder>(202);
    std::cout << "   - Original Owner Address: " << original_owner.get() << "\n";

    // Ownership MUST be transferred explicitly using std::move
    std::unique_ptr<ResourceHolder> new_owner = std::move(original_owner);

    std::cout << "   - After move:\n";
    std::cout << "     - Original pointer 'original_owner' is now empty (nullptr): " << (original_owner ? "Not Null" : "Null") << "\n";
    std::cout << "     - New pointer 'new_owner' is the sole owner: " << new_owner->getData() << " (Address: " << new_owner.get() << ")\n";

    pause_and_clear();

    // C. Releasing the raw pointer (Dangerous, defeats the purpose)
    std::cout << "C. Releasing the Raw Pointer ('release()' Method):\n";
    std::unique_ptr<ResourceHolder> last_ptr = std::make_unique<ResourceHolder>(303);
    std::cout << "   - unique_ptr is managing value: " << last_ptr->getData() << " (Address: " << last_ptr.get() << ")\n";

    // Get the raw pointer, and unique_ptr relinquishes ownership (it becomes nullptr).
    ResourceHolder* raw_handle = last_ptr.release();
    s_dynamic_allocations++; // Track the released resource manually

    std::cout << "   - unique_ptr is now empty: " << (last_ptr ? "Not Null" : "Null") << "\n";
    std::cout << "   - Raw handle is now the owner. Address: " << raw_handle << "\n";

    // We are now responsible for manual deletion!
    delete raw_handle;
    s_dynamic_allocations--;
    raw_handle = nullptr;
    std::cout << "   - Raw memory manually cleaned up.\n";

    std::cout << "\nUnique pointer demonstration complete.\n";
}

// -----------------------------------------------------------------------------------------

/**
 * @brief Demonstrates the shared ownership model of std::shared_ptr, using a
 * reference count, and the non-owning nature of std::weak_ptr.
 */
void shared_and_weak_pointer_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 5B: SHARED & WEAK POINTERS (SHARED OWNERSHIP)\n";
    std::cout << "========================================================================================\n";

    // A. Shared Pointer Basics and Reference Counting
    std::cout << "A. Shared Pointer Reference Counting:\n";

    // Use std::make_shared (recommended) for efficient allocation
    std::shared_ptr<ResourceHolder> s_ptr_original = std::make_shared<ResourceHolder>(404);

    std::cout << "   - Original Ref Count: " << s_ptr_original.use_count() << "\n"; // Count = 1

    {
        // Create another shared_ptr pointing to the SAME resource
        std::shared_ptr<ResourceHolder> s_ptr_copy_1 = s_ptr_original;
        std::shared_ptr<ResourceHolder> s_ptr_copy_2 = s_ptr_copy_1;

        std::cout << "   - Current Ref Count (inside scope): " << s_ptr_original.use_count() << "\n"; // Count = 3

        // s_ptr_copy_1 and s_ptr_copy_2 go out of scope here.
    } // Ref count drops back to 1.
    std::cout << "   - After copies go out of scope, Ref Count: " << s_ptr_original.use_count() << "\n"; // Count = 1

    pause_and_clear();

    // B. Weak Pointers
    // Weak pointers DO NOT affect the reference count and are used to prevent
    // strong circular references which would cause memory leaks.
    std::cout << "B. Weak Pointers (Non-Owning):\n";

    std::weak_ptr<ResourceHolder> w_ptr_non_owner = s_ptr_original;

    std::cout << "   - Shared Ref Count (after weak creation): " << s_ptr_original.use_count() << "\n"; // Still 1

    // Accessing weak_ptr requires converting it to a shared_ptr first using 'lock()'
    if (auto shared_access = w_ptr_non_owner.lock()) {
        std::cout << "   - Weak pointer successfully locked and accessed. Value: " << shared_access->getData() << "\n";
        std::cout << "   - Ref Count while locked (temporarily 2): " << shared_access.use_count() << "\n";
    } else {
        std::cout << "   - Weak pointer failed to lock (resource already deleted).\n";
    }

    // Now, explicitly destroy the shared_ptr
    s_ptr_original.reset(); // This is the last owner, so the ResourceHolder is deleted.
    std::cout << "   - Shared pointer manually reset (Resource deleted).\n";

    // Try to access the weak pointer again
    if (w_ptr_non_owner.expired()) {
        std::cout << "   - Weak pointer is now expired (resource gone).\n";
    }

    std::cout << "\nSmart pointer demonstration complete.\n";
}

// =========================================================================================
// SECTION 6: FUNCTION POINTERS AND CALLBACKS
// =========================================================================================

// --- Helper Math Functions ---

/**
 * @brief Simple addition function.
 */
int add(int a, int b) {
    return a + b;
}

/**
 * @brief Simple subtraction function.
 */
int subtract(int a, int b) {
    return a - b;
}

/**
 * @brief A 'callback' function that accepts a function pointer.
 * @param x First operand.
 * @param y Second operand.
 * @param op The function pointer (MathOperation) to execute.
 * @return The result of the operation.
 */
int perform_operation(int x, int y, MathOperation op) {
    std::cout << "   [Callback] Performing operation on " << x << " and " << y << "...\n";
    return op(x, y);
}

/**
 * @brief Demonstrates using pointers to functions for dynamic invocation (callbacks).
 */
void function_pointer_and_callback_demo() {
    std::cout << "\n========================================================================================\n";
    std::cout << "SECTION 6: FUNCTION POINTERS AND CALLBACKS\n";
    std::cout << "========================================================================================\n";

    // A. Declaration and Initialization of a Function Pointer
    // MathOperation is defined as: int (*)(int, int)
    MathOperation op_ptr = nullptr;

    // The function name (add) decays into a pointer to the function
    op_ptr = add;

    std::cout << "A. Direct Function Pointer Use:\n";
    int result_a = op_ptr(10, 5);
    std::cout << "   - Result of Add (10, 5) via pointer: " << result_a << "\n";
    std::cout << "   - Address of 'add' function: " << (void*)op_ptr << "\n";

    op_ptr = subtract;
    int result_b = (*op_ptr)(10, 5); // You can use or omit the * dereference operator
    std::cout << "   - Result of Subtract (10, 5) via pointer: " << result_b << "\n";
    std::cout << "   - Address of 'subtract' function: " << (void*)op_ptr << "\n";

    pause_and_clear();

    // B. Function Pointers as Arguments (Callback Pattern)
    std::cout << "B. Function Pointers as Arguments (Callback):\n";

    int val1 = 50;
    int val2 = 30;
    int result_add = perform_operation(val1, val2, add);
    std::cout << "   - Result of (50 + 30) using 'add' callback: " << result_add << "\n";

    int result_sub = perform_operation(val1, val2, subtract);
    std::cout << "   - Result of (50 - 30) using 'subtract' callback: " << result_sub << "\n";

    std::cout << "\nFunction pointer demonstration complete.\n";
}

// =========================================================================================
// LINKED LIST HELPERS (for Section 4)
// =========================================================================================

/**
 * @brief Appends a new node to the end of a linked list.
 * @param head_ref A pointer to the head pointer (Node**), allowing modification of the head.
 * @param new_data The data for the new node.
 */
void append_node(Node** head_ref, int new_data) {
    // 1. Allocate the new Node dynamically
    Node* new_node = new Node;
    s_dynamic_allocations++;

    // Used to traverse the list
    Node* last = *head_ref;

    // 2. Put in the data
    new_node->data = new_data;

    // 3. New node is always the last node, so its next is NULL
    new_node->next = nullptr;

    // 4. If the Linked List is empty, then make the new node as head
    if (*head_ref == nullptr) {
        *head_ref = new_node;
        return;
    }

    // 5. Else traverse till the last node
    while (last->next != nullptr) {
        last = last->next;
    }

    // 6. Change the next of the last node
    last->next = new_node;
}

/**
 * @brief Prints the contents of a linked list starting from the given node.
 */
void print_list(Node* node) {
    int index = 0;
    while (node != nullptr) {
        std::cout << "     Node [" << index++ << "]: Data=" << node->data << ", Address=" << node << "\n";
        node = node->next; // Move to the next node using the 'next' pointer
    }
}

/**
 * @brief Deletes all nodes in the linked list and releases the memory.
 * Uses a double pointer (Node**) to set the original head pointer to nullptr.
 */
void delete_list(Node** head_ref) {
    Node* current = *head_ref;
    Node* next;

    while (current != nullptr) {
        next = current->next; // Save the pointer to the next node
        std::cout << "   - Deleting node with data: " << current->data << " at address: " << current << "\n";
        delete current;       // Delete the current node's memory
        s_dynamic_allocations--;
        current = next;       // Move to the next saved pointer
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // Visual pause for effect
    }

    *head_ref = nullptr; // Set the head pointer in the caller's context to NULL
}

// =========================================================================================
// UTILITY FUNCTION
// =========================================================================================

/**
 * @brief Pauses the console output and clears the screen for better readability.
 */
void pause_and_clear() {
    std::cout << "\n--- Press ENTER to continue to the next section... ---\n";
    std::cin.get();
    // Using a sequence of newlines instead of system("cls") for cross-platform compatibility
    for (int i = 0; i < 50; ++i) {
        std::cout << "\n";
    }
}

// --- End of PointerDemonstrator.cpp --- 
