## 1. Abstract
During peak examination periods, undergraduate students often struggle to manage multiple overlapping assignments, class tests, and complex course syllabi. Manual scheduling frequently leads to missed deadlines or inefficient study orders where advanced topics are attempted before foundational concepts. This project presents the **Exam Stress-Free Planner**, a C++ command-line application designed using Object-Oriented Programming (OOP) principles without any Standard Template Library (STL) dependencies. By integrating a custom **Min-Heap**, a **Directed Graph** with Topological Sorting, and an **Undo Stack**, the system automates deadline prioritization, resolves topic prerequisites, and provides fault-tolerant task management.

---

## 2. Introduction & Problem Statement
### 2.1 Background
University coursework requires balancing continuous assessments alongside final exam preparation. A student typically faces two core challenges:
1. **Urgency Blindness:** Failing to identify which pending task has the tightest deadline when new tasks are continuously added.
2. **Dependency Confusion:** Studying interrelated syllabus modules in a suboptimal sequence.

### 2.2 Objectives
- Implement a custom **Min-Heap** class to maintain deadlines sorted by remaining days (`daysLeft`).
- Construct a **Directed Graph** class utilizing Depth-First Search (DFS) **Topological Sort** to recommend a valid study sequence.
- Design a **Stack** class to support $O(1)$ Undo operations for accidental task additions or completions.
- Maintain strict **Zero-STL compliance** using encapsulated C++ classes, constructors, and fixed-size arrays.

---

## 3. System Architecture & Methodology
The software follows an Object-Oriented modular architecture consisting of two data model classes (`Task`, `Action`) and three core data structure classes (`MinHeap`, `UndoStack`, `StudyGraph`).

### 3.1 System Workflow Diagram
```text
                    +-----------------------------------+
                    |    User Interactive Menu (main)   |
                    +-----------------------------------+
                       /              |               \
                      /               |                \
                     v                v                 v
          +---------------+   +---------------+   +---------------+
          |    MinHeap    |   |   UndoStack   |   |  StudyGraph   |
          |  (Deadlines)  |   | (Action Logs) |   | (Topic Order) |
          +---------------+   +---------------+   +---------------+
                 |                    |                   |
          [heapifyUp / Down]    [push / pop]      [DFS Topo Sort]
```

### 3.2 Module Descriptions
1. **`MinHeap` Class (Deadline Priority Queue):**
   - **Data Representation:** An array `Task arr[MAX_TASKS]` and an integer `size`.
   - **Mechanism:** Whenever a task is inserted, `heapifyUp()` compares its `daysLeft` with its parent node at $\lfloor(i-1)/2\rfloor$ and swaps them if the child is more urgent. When the most urgent task at `arr[0]` is completed via `extractMin()`, the last element moves to the root and `heapifyDown()` restores the heap invariant.
2. **`UndoStack` Class (Action Reversal):**
   - **Data Representation:** An array `Action arr[MAX_HISTORY]` and a `top` pointer initialized to `-1`.
   - **Mechanism:** Records every `"ADD"` and `"COMPLETE"` operation. Triggering Undo pops the latest `Action` object; if it was `"ADD"`, the task is removed from the heap via `deleteByName()`, and if it was `"COMPLETE"`, the task is re-inserted into the heap.
3. **`StudyGraph` Class (Prerequisite Resolver):**
   - **Data Representation:** A string array `topics[MAX_TOPICS]` and a 2D adjacency matrix `adj[MAX_TOPICS][MAX_TOPICS]`.
   - **Mechanism:** A directed edge `adj[u][v] = 1` indicates topic `u` is a prerequisite for topic `v`. Calling `getStudySequence()` initiates a DFS traversal across unvisited vertices, pushing completed vertices onto a temporary `topoStack` and printing them in reverse finishing order.

---

## 4. Complexity Analysis

| Data Structure | Operation | Best Case | Average Case | Worst Case | Space Complexity |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Min-Heap** | `insert()` | $\Omega(1)$ | $\Theta(\log N)$ | $O(\log N)$ | $O(N)$ |
| **Min-Heap** | `extractMin()` | $\Omega(\log N)$ | $\Theta(\log N)$ | $O(\log N)$ | $O(N)$ |
| **Min-Heap** | `traverse()` | $\Omega(N)$ | $\Theta(N)$ | $O(N)$ | $O(N)$ |
| **Undo Stack** | `push()` / `pop()` | $\Omega(1)$ | $\Theta(1)$ | $O(1)$ | $O(N)$ |
| **Directed Graph** | `addEdge()` | $\Omega(1)$ | $\Theta(1)$ | $O(1)$ | $O(V^2)$ |
| **Directed Graph** | `getStudySequence()` | $\Omega(V + E)$ | $\Theta(V + E)$ | $O(V + E)$ | $O(V)$ |

*Note: $N$ represents the number of tasks/history logs, $V$ represents the number of study topics, and $E$ represents the number of prerequisite dependencies.*

---

## 5. Sample Input & Output Execution

```text
=============================================
   EXAM STRESS-FREE PLANNER (CSE 2103)
=============================================
1. Add New Deadline (Task)
2. Complete Most Urgent Task
3. View All Pending Deadlines
4. Undo Last Task Action
5. Add Topic Prerequisite (Graph Edge)
6. Get Recommended Study Sequence
0. Exit
Enter your choice: 1
Enter Course Code (e.g., CSE 2103): CSE 2103
Enter Task Name (e.g., Lab Report): Heap Assignment
Enter Days Left: 4
Task added successfully!

Enter your choice: 1
Enter Course Code (e.g., CSE 2101): CSE 2101
Enter Task Name (e.g., Class Test 2): Class Test 2
Enter Days Left: 1
Task added successfully!

Enter your choice: 3

--- Pending Deadlines (Root is Most Urgent) ---
1. [CSE 2101] Class Test 2 -> 1 day(s) left
2. [CSE 2103] Heap Assignment -> 4 day(s) left

Enter your choice: 2
Completed Urgent Task: [CSE 2101] Class Test 2!

Enter your choice: 4
Undo Successful: Restored task 'Class Test 2'.

Enter your choice: 5
Enter Prerequisite Topic (Must read first): Recursion
Enter Target Topic (Read after prerequisite): DFS Traversal
Added Prerequisite: 'Recursion' must be studied before 'DFS Traversal'.

Enter your choice: 6

--- Recommended Study Sequence (Topological Order) ---
Step 1: Recursion
Step 2: DFS Traversal
```

---

## 6. Limitations & Future Scope
- **Cycle Detection:** Currently, the graph assumes prerequisites form a Directed Acyclic Graph (DAG). Future versions can include cycle detection to warn students of circular topic dependencies.
- **Persistent File Storage:** Adding file I/O (`fstream`) will allow tasks and study graphs to be saved automatically between program runs.

---

## 7. Conclusion
The **Exam Stress-Free Planner** successfully demonstrates how classical data structures solve real-world scheduling and dependency problems. Implementing `MinHeap`, `UndoStack`, and `StudyGraph` from scratch using C++ classes reinforced core concepts of memory management, algorithmic time complexity, and object-oriented encapsulation.