#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include <queue>
#include <limits>

using namespace std;

struct Task {
    string description;
    string category;     // work, personal, urgent, etc.
    string deadline;     // format: YYYY-MM-DD
    int priority;        // 1 = High, 2 = Medium, 3 = Low
    bool completed = false;
};

// Global list of tasks acting as our main database
vector<Task> tasks;

// --- FILE I/O FUNCTIONS ---

// Load tasks from file when program starts
void loadTasksFromFile() {
    ifstream file("task.txt");
    if (!file) {
        return; // File doesn't exist yet, which is fine
    }
    
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Task t;
        string priorityStr, completedStr;

        getline(ss, t.description, ',');
        getline(ss, t.category, ',');
        getline(ss, t.deadline, ',');
        getline(ss, priorityStr, ',');
        getline(ss, completedStr, ',');

        if (!priorityStr.empty() && !completedStr.empty()) {
            t.priority = stoi(priorityStr);
            t.completed = (completedStr == "1");
            tasks.push_back(t);
        }
    }
    file.close();
}

// Save tasks to file before exiting
void saveTasksToFile() {
    ofstream file("task.txt");
    if (!file) {
        cout << "Error opening file for saving.\n";
        return;
    }
    for (const auto& t : tasks) {
        file << t.description << "," << t.category << "," 
             << t.deadline << "," << t.priority << "," 
             << t.completed << "\n";
    }
    file.close();
    cout << "Tasks successfully saved to tasks.txt!\n";
}

// --- CORE FUNCTIONS ---

// Robust input function to handle integer inputs safely
int getValidIntInput() {
    int input;
    while (!(cin >> input)) {
        cout << "Invalid input. Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return input;
}

void addTask() {
    Task t;
    cout << "Enter task description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, t.description);

    cout << "Enter category (work, personal, urgent, etc.): ";
    getline(cin, t.category);

    cout << "Enter deadline (YYYY-MM-DD): ";
    getline(cin, t.deadline);

    cout << "Enter priority (1 = High, 2 = Medium, 3 = Low): ";
    t.priority = getValidIntInput();

    tasks.push_back(t);
    cout << "Task added successfully!\n";
}

// Custom comparator for the priority queue (Min-Heap)
struct ComparePriority {
    bool operator()(const Task& a, const Task& b) {
        return a.priority > b.priority; 
    }
};

// View tasks using a Priority Queue (DSA implementation)
void viewWithPriorityQueue() {
    if (tasks.empty()) {
        cout << "No tasks to display.\n";
        return;
    }

    priority_queue<Task, vector<Task>, ComparePriority> pq;
    for (const auto& t : tasks) {
        pq.push(t);
    }

    cout << "\n--- Tasks Ordered by Priority ---\n";
    int idx = 1;
    while (!pq.empty()) {
        Task t = pq.top();
        pq.pop();
        
        cout << "Task #" << idx++ << " [Priority: " << t.priority << "]\n";
        cout << "Description: " << t.description << "\n";
        cout << "Category: " << t.category << " | Deadline: " << t.deadline << "\n";
        cout << "Status: " << (t.completed ? "Completed" : "Pending") << "\n\n";
    }
}

// View tasks sorted by deadline
void viewByDeadline() {
    if (tasks.empty()) {
        cout << "No tasks to display.\n";
        return;
    }

    // Creating a copy to sort so we don't mess up the main vector's index order
    vector<Task> sortedTasks = tasks;
    sort(sortedTasks.begin(), sortedTasks.end(), [](Task &a, Task &b) {
        return a.deadline < b.deadline;
    });

    cout << "\n--- Tasks Ordered by Deadline ---\n";
    int idx = 1;
    for (const auto& t : sortedTasks) {
        cout << "Task #" << idx++ << " [Deadline: " << t.deadline << "]\n";
        cout << "Description: " << t.description << " | Priority: " << t.priority << "\n";
        cout << "Status: " << (t.completed ? "Completed" : "Pending") << "\n\n";
    }
}

void markCompleted() {
    if (tasks.empty()) { cout << "No tasks available.\n"; return; }
    
    cout << "Enter the standard index of the task to mark as completed: ";
    int taskNum = getValidIntInput();

    if (taskNum >= 1 && taskNum <= tasks.size()) {
        tasks[taskNum - 1].completed = true;
        cout << "Task marked as completed.\n";
    } else {
        cout << "Invalid task number.\n";
    }
}

void deleteTask() {
    if (tasks.empty()) { cout << "No tasks available.\n"; return; }

    cout << "Enter the standard index of the task to delete: ";
    int taskNum = getValidIntInput();

    if (taskNum >= 1 && taskNum <= tasks.size()) {
        tasks.erase(tasks.begin() + taskNum - 1);
        cout << "Task deleted successfully.\n";
    } else {
        cout << "Invalid task number.\n";
    }
}

// --- MAIN MENU ---

int main() {
    // Load existing data at startup
    loadTasksFromFile();
    int choice;

    do {
        cout << "\n=== Advanced Task Management System ===\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks by Priority (using Priority Queue)\n";
        cout << "3. View Tasks by Deadline\n";
        cout << "4. Mark Task as Completed\n";
        cout << "5. Delete Task\n";
        cout << "0. Save & Exit\n";
        cout << "Enter your choice: ";
        
        choice = getValidIntInput();

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewWithPriorityQueue(); break;
            case 3: viewByDeadline(); break;
            case 4: markCompleted(); break;
            case 5: deleteTask(); break;
            case 0: 
                saveTasksToFile();
                cout << "Exiting...\n"; 
                break;
            default: cout << "Invalid choice. Please select 0-5.\n"; break;
        }
    } while (choice != 0);

    return 0;
}

// for running the use this command 
// ./taskmanager.exe