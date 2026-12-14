#ifndef TASKGRAPH_H
#define TASKGRAPH_H

#include "ToDoList.h"
#include <map>
#include <set>
#include <string>
#include <vector>

enum class DependencyAddResult {
    Success,
    TaskNotFound,
    SelfDependency,
    DuplicateDependency,
    CycleDetected
};

class TaskGraph {
private:
    // Directed Graph adjacency list
    std::map<int, std::vector<int>> adjacencyList;

    static void insertSorted(std::vector<int>& values, int value);
    bool hasCycle() const;
    void printBranchRecursive(int parentId,
        const std::string& prefix,
        const ToDoList& todoList,
        std::set<int>& expandedTasks,
        std::set<int>& activePath) const;

public:
    void addTaskVertex(int taskId);
    void removeTaskVertex(int taskId);
    bool hasVertex(int taskId) const;
    bool dependencyExists(int prerequisiteId, int dependentId) const;

    DependencyAddResult addDependency(int prerequisiteId, int dependentId);
    bool removeDependency(int prerequisiteId, int dependentId);

    std::vector<int> getPrerequisites(int taskId) const;
    std::vector<int> getDependents(int taskId) const;
    std::vector<int> getIncompletePrerequisites(int taskId, const ToDoList& todoList) const;
    bool hasIncompletePrerequisites(int taskId, const ToDoList& todoList) const;

    std::vector<int> getTopologicalOrder() const;

    void displayTaskDependencies(int taskId, const ToDoList& todoList) const;
    void displayDependencyGraph(const ToDoList& todoList) const;
};

#endif
