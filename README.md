# C++ To-Do List Manager (CSC320)

## Features

1. **Display To-Do List** – View all tasks with ID, name, description, status, and due date.
2. **Add Task** – Create tasks with validated status (`Not Started`, `In Progress`, `Completed`) and calendar-checked `YYYY-MM-DD` due dates.
3. **Modify Task** – Update task fields while preventing tasks with incomplete prerequisites from being marked `Completed`.
4. **Delete Task** – Remove a task and clean up all connected dependencies.
5. **Sort Tasks** – Sort tasks by Name, Status, or Due Date (ascending or descending) using **Insertion Sort**.
6. **Manage Task Dependencies** – Link existing tasks, create new tasks and link them immediately as prerequisites or dependents, remove dependencies, or inspect a task's dependencies. Prevents self-dependencies, duplicates, and cycles.
7. **View Dependency Graph** – Displays an ASCII tree of task dependencies using **Depth-First Search (DFS)**.
8. **View Task Completion Order** – Computes a valid task order using **Topological Sort (Kahn's Algorithm)** with smallest-ID tie-breaking.
9. **Exit** – Confirm and exit the program.

## Project Files

- `main.cpp` – Menu interface and input validation
- `Task.h` / `Task.cpp` – `Task` class and `YYYY-MM-DD` date validation
- `ToDoList.h` / `ToDoList.cpp` – `ToDoList` storage (`std::vector`) and Insertion Sort
- `TaskGraph.h` / `TaskGraph.cpp` – Directed Acyclic Graph (`std::map` adjacency list), cycle detection, DFS tree printing, and Kahn's Topological Sort
