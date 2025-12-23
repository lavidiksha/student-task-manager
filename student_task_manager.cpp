#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <queue>

using namespace std;

// Task structure
struct Task {
    int id;
    string name;
    int priority;
};

// Comparator for Max Heap
struct Compare {
    bool operator()(Task a, Task b) {
        return a.priority < b.priority;
    }
};

// Display task
void displayTask(Task t) {
    cout << "ID: " << t.id
         << ", Name: " << t.name
         << ", Priority: " << t.priority << endl;
}

// Binary Search by Task ID
int binarySearch(vector<Task>& tasks, int id) {
    int low = 0, high = tasks.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (tasks[mid].id == id)
            return mid;
        else if (tasks[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    vector<Task> tasks;
    stack<Task> undoStack;
    priority_queue<Task, vector<Task>, Compare> pq;

    int choice;

    do {
        cout << "\n--- Smart Student Task Manager ---\n";
        cout << "1. Add Task\n";
        cout << "2. View All Tasks\n";
        cout << "3. Search Task by ID (Binary Search)\n";
        cout << "4. View Highest Priority Task (Heap)\n";
        cout << "5. Undo Last Task (Stack)\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Task t;
            cout << "Enter Task ID: ";
            cin >> t.id;
            cout << "Enter Task Name: ";
            cin.ignore();
            getline(cin, t.name);
            cout << "Enter Priority (1-10): ";
            cin >> t.priority;

            tasks.push_back(t);
            undoStack.push(t);
            pq.push(t);

            sort(tasks.begin(), tasks.end(),
                 [](Task a, Task b) {
                     return a.id < b.id;
                 });

            cout << "Task Added Successfully!\n";
        }

        else if (choice == 2) {
            if (tasks.empty()) {
                cout << "No tasks available.\n";
            } else {
                for (auto t : tasks)
                    displayTask(t);
            }
        }

        else if (choice == 3) {
            int id;
            cout << "Enter Task ID to search: ";
            cin >> id;

            int index = binarySearch(tasks, id);
            if (index != -1)
                displayTask(tasks[index]);
            else
                cout << "Task not found.\n";
        }

        else if (choice == 4) {
            if (pq.empty()) {
                cout << "No tasks available.\n";
            } else {
                cout << "Highest Priority Task:\n";
                displayTask(pq.top());
            }
        }

        else if (choice == 5) {
            if (undoStack.empty()) {
                cout << "Nothing to undo.\n";
            } else {
                Task last = undoStack.top();
                undoStack.pop();

                tasks.erase(
                    remove_if(tasks.begin(), tasks.end(),
                              [&](Task t) {
                                  return t.id == last.id;
                              }),
                    tasks.end()
                );

                cout << "Last task undone.\n";
            }
        }

    } while (choice != 6);

    cout << "Exiting Program.\n";
    return 0;
}