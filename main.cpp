#include <iostream>
#include <string>

using namespace std;

const int MAX_TASKS = 100;
const int MAX_TOPICS = 50;
const int MAX_HISTORY = 100;

class Task {
public:
    string name;     
    string course;   
    int daysLeft;    
};

class Action {
public:
    string type;     
    Task task;       
};
class MinHeap {
private:
    Task arr[MAX_TASKS];
    int size;

    void swapTasks(Task &a, Task &b) {
        Task temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (arr[index].daysLeft < arr[parent].daysLeft) {
                swapTasks(arr[index], arr[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size && arr[left].daysLeft < arr[smallest].daysLeft) {
                smallest = left;
            }
            if (right < size && arr[right].daysLeft < arr[smallest].daysLeft) {
                smallest = right;
            }

            if (smallest != index) {
                swapTasks(arr[index], arr[smallest]);
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() {
        size = 0;
    }

    bool insert(Task t) {
        if (size >= MAX_TASKS) {
            cout << "[Error] Task list is full (Heap Overflow)!\n";
            return false;
        }
        arr[size] = t;
        heapifyUp(size);
        size++;
        return true;
    }

    bool extractMin(Task &removedTask) {
        if (size <= 0) {
            cout << "[Error] No pending tasks (Heap Underflow)!\n";
            return false;
        }
        removedTask = arr[0];
        arr[0] = arr[size - 1];
        size--;
        heapifyDown(0);
        return true;
    }

    void deleteByName(string taskName) {
        int foundIndex = -1;
        for (int i = 0; i < size; i++) {
            if (arr[i].name == taskName) {
                foundIndex = i;
                break;
            }
        }
        if (foundIndex != -1) {
            arr[foundIndex] = arr[size - 1];
            size--;
            heapifyDown(foundIndex);
            heapifyUp(foundIndex);
        }
    }

    void traverse() {
        if (size == 0) {
            cout << "No pending tasks! Enjoy your stress-free time.\n";
            return;
        }
        cout << "\n--- Pending Deadlines (Root is Most Urgent) ---\n";
        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". [" << arr[i].course << "] " << arr[i].name 
                 << " -> " << arr[i].daysLeft << " day(s) left\n";
        }
    }
};
class UndoStack {
private:
    Action arr[MAX_HISTORY];
    int top;

public:
    UndoStack() {
        top = -1;
    }

    void push(string actionType, Task t) {
        if (top >= MAX_HISTORY - 1) {
            cout << "[Warning] Undo history full!\n";
            return;
        }
        top++;
        arr[top].type = actionType;
        arr[top].task = t;
    }

    bool pop(Action &lastAction) {
        if (top < 0) {
            return false; 
        }
        lastAction = arr[top];
        top--;
        return true;
    }
};