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
class StudyGraph {
private:
    string topics[MAX_TOPICS];
    int adj[MAX_TOPICS][MAX_TOPICS];
    int topicCount;

    int getOrAddTopic(string name) {
        for (int i = 0; i < topicCount; i++) {
            if (topics[i] == name) return i;
        }
        if (topicCount < MAX_TOPICS) {
            topics[topicCount] = name;
            return topicCount++;
        }
        return -1;
    }

    void dfs(int node, bool visited[], int topoStack[], int &stackTop) {
        visited[node] = true;

        for (int i = 0; i < topicCount; i++) {
            if (adj[node][i] == 1 && !visited[i]) {
                dfs(i, visited, topoStack, stackTop);
            }
        }
        topoStack[++stackTop] = node;
    }

public:

    StudyGraph() {
        topicCount = 0;
        for (int i = 0; i < MAX_TOPICS; i++) {
            for (int j = 0; j < MAX_TOPICS; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addEdge(string prereq, string nextTopic) {
        int u = getOrAddTopic(prereq);
        int v = getOrAddTopic(nextTopic);
        if (u != -1 && v != -1) {
            adj[u][v] = 1;
            cout << "Added Prerequisite: '" << prereq << "' must be studied before '" << nextTopic << "'.\n";
        }
    }

    void getStudySequence() {
        if (topicCount == 0) {
            cout << "No study topics added yet!\n";
            return;
        }

        bool visited[MAX_TOPICS] = {false};
        int topoStack[MAX_TOPICS];
        int stackTop = -1;

        for (int i = 0; i < topicCount; i++) {
            if (!visited[i]) {
                dfs(i, visited, topoStack, stackTop);
            }
        }

        cout << "\n--- Recommended Study Sequence ---\n";
        int step = 1;
        while (stackTop >= 0) {
            int topicIndex = topoStack[stackTop--];
            cout << "Step " << step++ << ": " << topics[topicIndex] << "\n";
        }
    }
};
int main() {
    MinHeap deadlineHeap;
    UndoStack historyStack;
    StudyGraph syllabusGraph;

    int choice;

    while (true) {
        cout << "   EXAM STRESS-FREE PLANNER (CSE 2103)\n";
        cout << "1. Add New Deadline (Task)\n";
        cout << "2. Complete Most Urgent Task\n";
        cout << "3. View All Pending Deadlines\n";
        cout << "4. Undo Last Task Action\n";
        cout << "5. Add Topic Prerequisite (Graph Edge)\n";
        cout << "6. Get Recommended Study Sequence\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[Error] Invalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting...\n";
            break;
        }

        switch (choice) {
            case 1: {
                Task t;
                cin.ignore();
                cout << "Enter Course Code : ";
                getline(cin, t.course);
                cout << "Enter Task Name : ";
                getline(cin, t.name);
                cout << "Enter Days Left: ";
                cin >> t.daysLeft;

                if (deadlineHeap.insert(t)) {
                    historyStack.push("ADD", t);
                    cout << "Task added successfully!\n";
                }
                break;
            }
            case 2: {
                Task completed;
                if (deadlineHeap.extractMin(completed)) {
                    historyStack.push("COMPLETE", completed);
                    cout << "Completed Urgent Task: [" << completed.course << "] " 
                         << completed.name << "!\n";
                }
                break;
            }
            case 3: {
                deadlineHeap.traverse();
                break;
            }
            case 4: {
                Action last;
                if (historyStack.pop(last)) {
                    if (last.type == "ADD") {
                        deadlineHeap.deleteByName(last.task.name);
                        cout << "Undo Successful: Removed recently added task '" << last.task.name << "'.\n";
                    } else if (last.type == "COMPLETE") {
                        deadlineHeap.insert(last.task);
                        cout << "Undo Successful: Restored task '" << last.task.name << "'.\n";
                    }
                } else {
                    cout << "[Error] Nothing to undo (Stack Underflow)!\n";
                }
                break;
            }
            case 5: {
                string u, v;
                cin.ignore();
                cout << "Enter Prerequisite Topic (Must read first): ";
                getline(cin, u);
                cout << "Enter Target Topic (Read after prerequisite): ";
                getline(cin, v);
                syllabusGraph.addEdge(u, v);
                break;
            }
            case 6: {
                syllabusGraph.getStudySequence();
                break;
            }
            default:
                cout << "[Error] Invalid choice! Try again.\n";
        }
    }
}
