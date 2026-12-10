# Data-Structures

[![Top language](https://img.shields.io/github/languages/top/ayesharamzan66/Data-Structures)](https://github.com/ayesharamzan66/Data-Structures)
[![Last commit](https://img.shields.io/github/last-commit/ayesharamzan66/Data-Structures)](https://github.com/ayesharamzan66/Data-Structures/commits/main)
[![Stars](https://img.shields.io/github/stars/ayesharamzan66/Data-Structures?style=flat)](https://github.com/ayesharamzan66/Data-Structures/stargazers)

A collection of C++ projects and practice programs developed to understand and implement different data structures and algorithms, including trees, heaps, graphs, stacks, queues, and linked lists.

## Table of Contents

- [Built With](#built-with)
- [About this Repository](#about-this-repository)
- [Projects](#projects)
- [Data Structures Used](#data-structures-used)
- [Repository Structure](#repository-structure)
- [How to Run](#how-to-run)

## Built With

- C++ (100%)

---

## About This Repository

This repository focuses on understanding the logic, implementation, and practical applications of data structures using C++.

It covers:

- Linear and non-linear data structures.
- Static and dynamic memory allocation.
- Pointers and linked structures.
- Searching and sorting techniques.
- Tree-based data organization.
- Priority-based processing.
- Graph-based connections and route finding.
- Problem-solving through practical C++ applications.

The implementations emphasize understanding how data structures work internally and how they can be used to organize and process information efficiently.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| Object-Oriented Programming | Organizing program functionality |
| Pointers | Dynamic memory and linked structures |
| File Handling | Reading and writing data |
| Git & GitHub | Version control and project management |

---

# Projects

## 1. Flight Management System

<sub>Location: `flight_management_project/`</sub>

A C++ application designed to manage flight records, prioritize flight availability, and find connections between airports.

This is the main integrated project in the repository. It combines three major data structures: **Binary Search Tree, Max Heap, and Graph**.

### Data Structures Used

**Module 1 — Binary Search Tree (BST)**

The BST manages the master flight records.

Key functionality:
- Insert new flight records.
- Search for flights using their IDs.
- Delete existing flight records.
- Organize flight information using BST ordering.
- Display and traverse flight records.

**Module 2 — Max Heap**

The Max Heap manages flight availability and prioritization.

Key functionality:
- Insert flights into the heap.
- Maintain the max-heap property.
- Calculate flight priorities.
- Perform heapify-up and heapify-down operations.
- Retrieve the highest-priority flight.
- Handle priority-based flight processing.

Flight priorities are determined using flight status and delay information, with additional tie-breaking rules where applicable.

**Module 3 — Graph (Airport Network and Route Finder)**

The Graph represents connections between airports using available flights.

Key functionality:
- Represent airports as graph vertices.
- Represent flight connections as graph edges.
- Connect the airport network using flight information.
- Find routes between selected airports.
- Display possible airport connections.

### How the Modules Work Together

The three data structures have separate responsibilities but work together as one system:

| Data Structure | Responsibility |
|---|---|
| BST | Stores master flight records |
| Max Heap | Manages flight availability and priorities |
| Graph | Represents airport connections and supports route finding |

The BST maintains the main flight information, the Max Heap handles priority-based availability, and the Graph uses flight connections to represent the airport network.

This project demonstrates how multiple data structures can be integrated to solve a larger problem rather than implementing each structure independently.

---

## 2. Campus Food Court Management System

<sub>File: `campus_food_court.cpp`</sub>

A C++ program that models the operations of a campus food court.

Main functionalities:
- Menu management.
- Food ordering and order processing.
- Managing customer orders.
- Tray management.
- Organizing food court operations through structured programming.

The project demonstrates how programming concepts can be applied to manage a real-world campus environment.

## 3. Palindrome Checker Using Stack and Queue

<sub>File: `palindrome_stack_queue.cpp`</sub>

A program that checks whether a given string is a palindrome using two fundamental linear data structures.

**Concepts demonstrated:**
- Stack operations (LIFO).
- Queue operations (FIFO).
- Push and pop operations.
- Enqueue and dequeue operations.
- Comparing characters to determine whether a string reads the same forward and backward.

This exercise demonstrates how stacks and queues can be used together to solve a string-processing problem.

## 4. Routine and Urgent Helpdesk System

<sub>File: `routine_urgent_helpdesk.cpp`</sub>

A C++ helpdesk application designed around the handling of routine and urgent assistance requests.

The program focuses on organizing requests according to their category and handling requirements.

**Concepts explored:**
- Request management.
- Priority-based processing.
- Organizing routine and urgent requests.
- Applying data structures to a helpdesk scenario.

## 5. Ticket Management System

<sub>File: `ticket_management.cpp`</sub>

A ticket management application that uses a **Singly Linked List (SLL) and Stack** to organize and process tickets.

**Concepts demonstrated:**
- Singly linked list implementation.
- Dynamic memory allocation.
- Node creation and deletion.
- Pointer manipulation.
- Stack operations.
- Managing and processing ticket records.

---

# Data Structures Covered

The repository includes practical implementations and applications of the following concepts:

| Data Structure | Main Concepts |
|---|---|
| Arrays | Indexing and element access |
| Stacks | LIFO operations |
| Queues | FIFO operations |
| Singly Linked Lists | Dynamic nodes and pointers |
| Binary Search Trees | Searching, insertion and deletion |
| Max Heaps | Heap property and priority management |
| Graphs | Vertices, edges and route finding |

### Algorithms and Related Concepts

- Linear searching and tree-based searching.
- Tree traversal.
- Heapify-up and heapify-down.
- Priority calculation.
- Graph representation and route finding.
- Time and space complexity.
- Big-O notation.

---
## Repository Structure

```text
Data-Structures/
│
├── flight_management_project/
│   ├── module1.cpp
│   ├── module2.cpp
│   └── integrated_module_1_2.cpp
│   └── module3_integrated_with_1_2.cpp
│
├── campus_food_court.cpp
├── palindrome_stack_queue.cpp
├── routine_urgent_helpdesk.cpp
├── ticket_management.cpp
└── README.md
```

## How to Run

You can run these C++ programs using any C++ compiler or IDE, such as Visual Studio, VS Code, Code::Blocks, or Dev-C++.

1. Download or clone this repository.
2. Extract the ZIP file if you downloaded the repository.
3. Open the project folder in your preferred C++ editor or IDE.
4. Select the `.cpp` file you want to run.
5. Compile and execute the program using your compiler.

### Compiling Using GCC

For standalone programs, use:

```bash
g++ filename.cpp -o program
```

For example:

```bash
g++ campus_food_court.cpp -o campus_food_court
```

### Running the Program

**Windows:**

```bash
program.exe
```

**Linux/macOS:**

```bash
./program
```

### Flight Management System

The Flight Management System contains three modules:

- `module1.cpp` – Binary Search Tree (BST)
- `module2.cpp` – Max Heap
- `integrated_module_1_2` -BST and Heap
- `module3_integrated_with_1_2.cpp` – Integrated project with BST, Max Heap, and Graph

Open the required module inside the `flight_management_project` folder and compile it separately.

**Requirements:**
- A C++ compiler (GCC or another compatible compiler).
- Any C++ editor or IDE of your choice.

**Note:** The actual compilation process may vary depending on the editor or IDE. Make sure to compile the integrated Flight Management System source file when you want to run the complete project.

---

# Learning Objectives

Through these projects, the repository explores:

1. Understanding how different data structures store and organize information.
2. Implementing data structures using C++.
3. Working with pointers and dynamic memory allocation.
4. Understanding the differences between linear and non-linear data structures.
5. Applying searching, sorting and traversal techniques.
6. Managing data through file handling.
7. Understanding priority-based operations.
8. Integrating multiple data structures into a single application.
9. Applying theoretical DSA concepts to practical programming problems.

---

GitHub: [@ayesharamzan66](https://github.com/ayesharamzan66)

Repository: [C++ Data Structures](https://github.com/ayesharamzan66/Data-Structures)

---

## Purpose

This repository serves as a collection of my Data Structures and Algorithms coursework, programming exercises, and practical C++ projects.

It reflects my learning journey in understanding data structures, implementing algorithms, and applying computer science concepts to solve programming problems.

**Learning by implementing. Understanding by building.**
