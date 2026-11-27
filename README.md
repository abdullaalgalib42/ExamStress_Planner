# Exam Stress-Free Planner (Deadline & Study Sequence Manager)

**Course:** Data Structures Lab (CSE 2103)  
**Language:** C++ (Object-Oriented Programming, Zero-STL)

## 📖 Overview
**Exam Stress-Free Planner** is a command-line desktop application built to help undergraduate students manage overlapping academic deadlines and organize their exam preparation logically. Instead of relying on C++ Standard Template Library (STL) containers, all underlying data structures—**Min-Heap**, **Directed Graph**, and **Stack**—are implemented entirely from scratch using custom C++ classes and static arrays.

---

## ✨ Key Features
1. **Automated Deadline Prioritization (Min-Heap):**
   - Stores tasks (Class Tests, Assignments, Final Exams) along with remaining days (`daysLeft`).
   - Always keeps the most urgent deadline at the root (`index 0`), allowing instant viewing and $O(\log N)$ extraction upon completion.
2. **Prerequisite Study Sequence Generator (Directed Graph & Topological Sort):**
   - Maps dependencies between study topics (e.g., *Arrays* $\rightarrow$ *Linked List* $\rightarrow$ *Trees*).
   - Uses **Depth-First Search (DFS)** based Topological Sorting to generate an optimal, step-by-step reading order.
3. **Fault-Tolerant Undo System (Stack):**
   - Tracks task additions (`ADD`) and completions (`COMPLETE`) in Last-In, First-Out (LIFO) order.
   - Allows students to instantly revert accidental operations in $O(1)$ time.
4. **Edge-Case Protection:**
   - Handles Heap Overflow/Underflow, Stack Underflow, empty graph states, and invalid non-numeric menu inputs gracefully.

---

## 🛠️ Data Structures & Complexity

| Data Structure | Purpose | Core Operations | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :---: | :---: |
| **Min-Heap** | Priority scheduling of deadlines | `insert()`, `extractMin()` | $O(\log N)$ | $O(N)$ |
| **Min-Heap** | Display all pending tasks | `traverse()` | $O(N)$ | $O(N)$ |
| **Stack** | Undo recent task modifications | `push()`, `pop()` | $O(1)$ | $O(N)$ |
| **Directed Graph** | Add topic prerequisite | `addEdge()` | $O(1)$ | $O(V^2)$ |
| **Directed Graph** | Generate study order (DFS) | `getStudySequence()` | $O(V + E)$ | $O(V + E)$ |

---

## 🚀 How to Compile and Run

### Prerequisites
- Any standard C++ compiler (`g++`, MinGW, Clang, or MSVC)
- IDE like Code::Blocks, VS Code, or Dev-C++ (or terminal)

### Using Terminal / Command Prompt
1. Save the source code as `main.cpp`.
2. Open your terminal in the project directory and compile:
   ```bash
   g++ main.cpp -o exam_planner
   ```
3. Run the executable:
   - **Windows:**
     ```bash
     exam_planner.exe
     ```
   - **Linux / macOS:**
     ```bash
     ./exam_planner
     ```

---

## 🖥️ Sample Usage Walkthrough
1. Choose **Option 1** to add tasks (e.g., `CSE 2103` - `Lab Report` with `2` days left; `MAT 2101` - `Quiz 2` with `1` day left).
2. Choose **Option 3** to verify that `Quiz 2` (1 day left) automatically moves to the top of the heap.
3. Choose **Option 2** to complete `Quiz 2`.
4. Accidentally completed it? Choose **Option 4 (Undo)** to restore `Quiz 2` back into the heap.
5. Choose **Option 5** to add study dependencies (`Pointers` $\rightarrow$ `Linked List`), then **Option 6** to view your recommended study order.
