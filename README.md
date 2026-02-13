# 📋 Advanced Task Management System (C++)

A robust, console-based CRUD (Create, Read, Update, Delete) application built in C++ to efficiently manage daily tasks. 

This project goes beyond a standard to-do list by implementing core **Data Structures and Algorithms (DSA)** for optimized task retrieval, alongside reliable **File I/O** for continuous data persistence.

## ✨ Key Features
* **Persistent Storage:** Tasks are automatically saved to and loaded from a local `tasks.txt` file, ensuring no data is lost between sessions.
* **Optimized Priority Sorting:** Utilizes a `std::priority_queue` (Min-Heap) to dynamically order and retrieve tasks based on urgency with $O(\log n)$ efficiency.
* **Deadline Tracking:** Allows users to view tasks strictly chronologically using standard C++ sorting algorithms.
* **Crash-Proof Input Handling:** Implements `std::cin` validation to clear buffers and prevent infinite loops when a user accidentally inputs invalid data types.

## 🧠 Algorithmic Focus
This project serves as a practical application of core DSA concepts:
* **Priority Queues (Heaps):** Instead of repeatedly sorting the entire dataset every time the user wants to see their most urgent tasks, the program pushes tasks into a Min-Heap, ensuring the highest-priority item is always accessible at the front.
* **Dynamic Arrays:** Employs `std::vector` for flexible, dynamic memory allocation of the standard task list.

## 🛠️ How to Compile and Run

Because this is a compiled C++ program, you will need to translate the source code into an executable file before running it.

### 1. Compile the Code
Open your terminal or command prompt, navigate to the folder containing the project, and run the C++ compiler (`g++`). 

*If your file name has spaces, make sure to use quotes:*
```bash
g++ "Task Management System.cpp" -o taskmanager