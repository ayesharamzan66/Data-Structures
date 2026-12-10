# Data Structures

A collection of C++ projects and practical implementations developed as part of my **Data Structures and Algorithms coursework**. This repository demonstrates the implementation of different data structures and algorithms through programming projects and problem-solving applications.

- [Projects](#projects)
- [Data Structures & Algorithms Covered](#data-structures--algorithms-covered)
- [Repository Structure](#repository-structure)
- [How to Run](#how-to-run)
 
---

## Technologies & Concepts

- **Language:** C++
- **Programming:** Object-Oriented Programming, functions, structures and pointers
- **Memory Management:** Static and dynamic memory allocation
- **File Handling:** Reading from and writing to files
- **Tools:** Git and GitHub

---

## Projects

### 1. Flight Management System

**Main Project | Binary Search Tree, Max Heap and Graph**

A C++ flight management application developed in three modules. The system manages flight records, handles flight priorities, and represents connections between airports to find possible routes.

The project demonstrates how multiple data structures can be integrated into one application, with each structure responsible for a different part of the system.

**Module 1 – Binary Search Tree (BST)**

The first module uses a Binary Search Tree to store and manage flight records. Each node contains flight information, including flight ID, source, destination, airline, departure time, ticket price and other details.

**Main operations:**
- Insert new flight records into the BST.
- Search for flights using their IDs.
- Delete existing flight records.
- Display flight records through tree traversal.
- Maintain the BST ordering property based on flight IDs.

**Module 2 – Max Heap**

The second module implements a Max Heap to manage flights according to their priority. Flights are assigned priorities based on their status and delay information.

**Main operations:**
- Insert flights into the Max Heap.
- Calculate and compare flight priorities.
- Use heapify-up to restore the heap after insertion.
- Use heapify-down to maintain the heap after removal.
- Apply tie-breaking conditions when flights have equal priorities.
- Display and process flights according to priority.

**Module 3 – Graph**

The third module introduces a Graph to represent the airport network. Airports are represented as vertices, while flight connections between airports are represented as edges.

**Main operations:**
- Represent airport connections using a graph.
- Add connections between airports based on available flights.
- Search for routes between source and destination airports.
- Explore airport connectivity using graph traversal.

**Integration of All Three Modules**

The complete system combines the three data structures:

- **BST:** Maintains the main flight records.
- **Max Heap:** Manages flight priorities and availability.
- **Graph:** Represents airport connections and supports route finding.

This integration demonstrates how different data structures can work together to solve a larger real-world problem.

---

### 2. Campus Food Court Management System

**Concepts: Queues, Lists and Structured Programming**

A C++ application designed to represent the basic operations of a campus food court. It focuses on organizing food items, handling customer orders, and managing trays through structured programming logic.

The project demonstrates how data structures can be applied to manage an ordering system and organize information.

**Main features:**
- Manage and display food court menu items.
- Handle customer food orders.
- Process orders using an organized sequence.
- Manage trays and their availability.
- Organize different food court operations using functions and programming structures.

**Purpose:** To understand how data structures and structured programming can be used to model everyday management systems.

---

### 3. Palindrome Checker Using Stack and Queue

**Concepts: Stack and Queue**

A C++ program that checks whether a given word or string is a palindrome. A palindrome is a sequence that reads the same forward and backward.

The program uses a Stack and a Queue to compare characters from opposite ends of the input.

**Stack – Last In, First Out (LIFO)**

Characters are inserted into the stack using the push operation and retrieved using pop. This reverses the order in which characters are processed.

**Queue – First In, First Out (FIFO)**

Characters are inserted into the queue using enqueue and retrieved using dequeue. This preserves their original order.

**Main operations:**
- Accept a string as input.
- Insert characters into the stack and queue.
- Remove characters from both structures.
- Compare the retrieved characters.
- Determine whether the input is a palindrome.

**Purpose:** To understand the differences between Stack and Queue operations and how they can be used together to solve a string-processing problem.

---

### 4. Routine and Urgent Helpdesk System

**Concepts: Request Management and Priority Processing**

A C++ helpdesk application designed to organize and process two categories of requests: routine requests and urgent requests.

The system demonstrates how requests can be managed according to their importance rather than treating every request in exactly the same way.

**Main features:**
- Handle routine helpdesk requests.
- Handle urgent helpdesk requests separately.
- Organize incoming requests for processing.
- Apply different processing priorities to request categories.
- Display and manage requests through the program.

**Purpose:** To demonstrate how data structures and programming logic can be applied to a practical helpdesk management scenario.

---

### 5. Ticket Management System

**Concepts: Singly Linked List and Stack**

A C++ ticket management application that demonstrates the use of dynamic data structures to store and process ticket records.

The project uses a Singly Linked List for managing ticket information and a Stack for ticket-processing operations.

**Singly Linked List**

Each node stores ticket information and a pointer to the next node. This allows ticket records to be connected dynamically.

**Main operations:**
- Create and insert ticket nodes.
- Store ticket information dynamically.
- Traverse the linked list to display tickets.
- Search for and manage ticket records.
- Delete nodes when required.

**Stack**

The stack is used to demonstrate ticket processing through the Last In, First Out (LIFO) principle.

**Main operations:**
- Push tickets onto the stack.
- Pop tickets from the stack.
- Access the most recently added ticket first.

**Purpose:** To understand dynamic memory allocation, pointers, linked list operations and stack implementation in a practical ticket management application.

---

## Data Structures & Algorithms Covered

| Category | Concepts |
|---|---|
| Linear Structures | Arrays, Stacks, Queues |
| Linked Structures | Singly Linked Lists, Pointers |
| Trees | Binary Search Trees, Tree Traversal |
| Heaps | Max Heap, Heapify Operations |
| Graphs | Vertices, Edges, Graph Traversal, Route Finding |
| Algorithms | Searching, Sorting, Priority Management |
| Analysis | Time Complexity, Space Complexity and Big-O Notation |

---

## Repository Structure

```text
Data-Structures/
│
├── flight_management_project/
│   ├── completeproject(module3)
│   ├── integrated(1,2)
│   ├── module1
│   ├── module2
│   ├── flights.txt
│   └── priority_flights.txt
│
├── campus_food_court.cpp
├── palindrome_stack_queue.cpp
├── routine_urgent_helpdesk.cpp
├── ticket_management.cpp
└── README.md
```

---

## How to Run

**Requirements:** A C++ compiler such as GCC, Visual Studio or Code::Blocks.

1. Clone or download this repository.
2. Open the required C++ source file in your preferred IDE.
3. Compile the source file.
4. Run the generated program.

Using GCC:

```bash
g++ filename.cpp -o program
```

For example:

```bash
g++ campus_food_court.cpp -o campus_food_court
```

For the Flight Management System, compile the required module or integrated project source file.

---

## Learning Outcomes

Through these projects, I have explored:

- Implementing linear and non-linear data structures in C++.
- Understanding pointers and dynamic memory allocation.
- Performing insertion, deletion, searching and traversal operations.
- Implementing stacks, queues, linked lists, trees, heaps and graphs.
- Managing records through file handling.
- Applying priority-based processing.
- Integrating multiple data structures into a single application.
- Understanding algorithm efficiency through Big-O notation.

---

## References

1. Dale, N. (2003). *C++ Plus Data Structures* (3rd ed.). Jones and Bartlett Publishers.
2. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). *Introduction to Algorithms* (3rd ed.). MIT Press.
