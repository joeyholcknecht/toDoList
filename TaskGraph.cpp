#include "TaskGraph.h"
#include <functional>
#include <iostream>
#include <queue>

// Keeps neighbor list sorted
void TaskGraph::insertSorted(std::vector<int>& values, int value) {
    std::vector<int>::iterator position = values.begin();
    while (position != values.end() && *position < value) {
        ++position;
    }
    values.insert(position, value);
}

void TaskGraph::addTaskVertex(int taskId) {
    if (adjacencyList.find(taskId) == adjacencyList.end()) {
        adjacencyList[taskId] = std::vector<int>();
    }
}

void TaskGraph::removeTaskVertex(int taskId) {
    adjacencyList.erase(taskId);
    for (std::map<int, std::vector<int>>::iterator mapIter = adjacencyList.begin();
        mapIter != adjacencyList.end();
        ++mapIter) {
        std::vector<int>& neighbors = mapIter->second;
        for (std::vector<int>::iterator vecIter = neighbors.begin(); vecIter != neighbors.end(); ) {
            if (*vecIter == taskId) {
                vecIter = neighbors.erase(vecIter);
            }
            else {
                ++vecIter;
            }
        }
    }
}

bool TaskGraph::hasVertex(int taskId) const {
    return adjacencyList.find(taskId) != adjacencyList.end();
}

bool TaskGraph::dependencyExists(int prerequisiteId, int dependentId) const {
    std::map<int, std::vector<int>>::const_iterator iterator = adjacencyList.find(prerequisiteId);
    if (iterator == adjacencyList.end()) {
        return false;
    }
    for (int neighborId : iterator->second) {
        if (neighborId == dependentId) {
            return true;
        }
    }
    return false;
}

// Cycle detection
bool TaskGraph::hasCycle() const {
    std::vector<int> order = getTopologicalOrder();
    return order.size() != adjacencyList.size();
}

DependencyAddResult TaskGraph::addDependency(int prerequisiteId, int dependentId) {
    if (!hasVertex(prerequisiteId) || !hasVertex(dependentId)) {
        return DependencyAddResult::TaskNotFound;
    }
    if (prerequisiteId == dependentId) {
        return DependencyAddResult::SelfDependency;
    }
    if (dependencyExists(prerequisiteId, dependentId)) {
        return DependencyAddResult::DuplicateDependency;
    }

    insertSorted(adjacencyList[prerequisiteId], dependentId);

    // Undo edge if it creates a cycle
    if (hasCycle()) {
        removeDependency(prerequisiteId, dependentId);
        return DependencyAddResult::CycleDetected;
    }

    return DependencyAddResult::Success;
}

bool TaskGraph::removeDependency(int prerequisiteId, int dependentId) {
    std::map<int, std::vector<int>>::iterator iterator = adjacencyList.find(prerequisiteId);
    if (iterator == adjacencyList.end()) {
        return false;
    }

    std::vector<int>& neighbors = iterator->second;
    for (std::vector<int>::iterator vecIter = neighbors.begin(); vecIter != neighbors.end(); ++vecIter) {
        if (*vecIter == dependentId) {
            neighbors.erase(vecIter);
            return true;
        }
    }
    return false;
}

std::vector<int> TaskGraph::getPrerequisites(int taskId) const {
    std::vector<int> prerequisites;
    for (const std::pair<const int, std::vector<int>>& entry : adjacencyList) {
        for (int dependentId : entry.second) {
            if (dependentId == taskId) {
                prerequisites.push_back(entry.first);
                break;
            }
        }
    }
    return prerequisites;
}

std::vector<int> TaskGraph::getDependents(int taskId) const {
    std::map<int, std::vector<int>>::const_iterator iterator = adjacencyList.find(taskId);
    if (iterator == adjacencyList.end()) {
        return std::vector<int>();
    }
    return iterator->second;
}

std::vector<int> TaskGraph::getIncompletePrerequisites(int taskId, const ToDoList& todoList) const {
    std::vector<int> prerequisites = getPrerequisites(taskId);
    std::vector<int> incompleteList;

    for (int prerequisiteId : prerequisites) {
        const Task* prerequisiteTask = todoList.findTaskById(prerequisiteId);
        if (prerequisiteTask != nullptr && prerequisiteTask->getStatus() != TaskStatus::Completed) {
            incompleteList.push_back(prerequisiteId);
        }
    }
    return incompleteList;
}

bool TaskGraph::hasIncompletePrerequisites(int taskId, const ToDoList& todoList) const {
    return !getIncompletePrerequisites(taskId, todoList).empty();
}

// Topological Sort (Kahn's Algorithm)
std::vector<int> TaskGraph::getTopologicalOrder() const {
    std::map<int, int> indegree;
    for (const std::pair<const int, std::vector<int>>& entry : adjacencyList) {
        indegree[entry.first] = 0;
    }

    for (const std::pair<const int, std::vector<int>>& entry : adjacencyList) {
        for (int dependentId : entry.second) {
            ++indegree[dependentId];
        }
    }

    // Min-heap for smallest ID tie-breaking
    std::priority_queue<int, std::vector<int>, std::greater<int>> readyQueue;
    for (const std::pair<const int, int>& entry : indegree) {
        if (entry.second == 0) {
            readyQueue.push(entry.first);
        }
    }

    std::vector<int> completionOrder;
    while (!readyQueue.empty()) {
        int currentTaskId = readyQueue.top();
        readyQueue.pop();
        completionOrder.push_back(currentTaskId);

        std::map<int, std::vector<int>>::const_iterator iterator = adjacencyList.find(currentTaskId);
        if (iterator != adjacencyList.end()) {
            for (int dependentId : iterator->second) {
                --indegree[dependentId];
                if (indegree[dependentId] == 0) {
                    readyQueue.push(dependentId);
                }
            }
        }
    }

    return completionOrder;
}

void TaskGraph::displayTaskDependencies(int taskId, const ToDoList& todoList) const {
    const Task* targetTask = todoList.findTaskById(taskId);
    if (targetTask == nullptr) {
        std::cout << "Task ID " << taskId << " was not found.\n";
        return;
    }

    std::vector<int> prerequisites = getPrerequisites(taskId);
    std::vector<int> dependents = getDependents(taskId);

    std::cout << "\nDependencies for [" << taskId << "] " << targetTask->getName() << ":\n";
    std::cout << "  Prerequisites (must be completed first):\n";
    if (prerequisites.empty()) {
        std::cout << "    (None)\n";
    }
    else {
        for (int prereqId : prerequisites) {
            const Task* prereqTask = todoList.findTaskById(prereqId);
            if (prereqTask != nullptr) {
                std::cout << "    [" << prereqId << "] " << prereqTask->getName()
                    << " (" << prereqTask->getStatusString() << ")\n";
            }
        }
    }

    std::cout << "  Dependents (waiting on this task):\n";
    if (dependents.empty()) {
        std::cout << "    (None)\n";
    }
    else {
        for (int depId : dependents) {
            const Task* depTask = todoList.findTaskById(depId);
            if (depTask != nullptr) {
                std::cout << "    [" << depId << "] " << depTask->getName()
                    << " (" << depTask->getStatusString() << ")\n";
            }
        }
    }
}

// Recursive DFS to print dependency branches
void TaskGraph::printBranchRecursive(int parentId,
    const std::string& prefix,
    const ToDoList& todoList,
    std::set<int>& expandedTasks,
    std::set<int>& activePath) const {
    std::map<int, std::vector<int>>::const_iterator iterator = adjacencyList.find(parentId);
    if (iterator == adjacencyList.end()) {
        return;
    }

    const std::vector<int>& children = iterator->second;
    for (std::size_t index = 0; index < children.size(); ++index) {
        int childId = children[index];
        bool isLastChild = (index + 1 == children.size());
        const Task* childTask = todoList.findTaskById(childId);
        std::string childName = (childTask != nullptr) ? childTask->getName() : "Unknown Task";

        std::cout << prefix << " |\n";

        if (activePath.count(childId) > 0) {
            std::cout << prefix << " +--> [" << childId << "] " << childName << " (cycle reference)\n";
        }
        else if (expandedTasks.count(childId) > 0) {
            std::cout << prefix << " +--> [" << childId << "] " << childName << " (see above)\n";
        }
        else {
            std::cout << prefix << " +--> [" << childId << "] " << childName << "\n";
            expandedTasks.insert(childId);

            std::map<int, std::vector<int>>::const_iterator childIter = adjacencyList.find(childId);
            if (childIter != adjacencyList.end() && !childIter->second.empty()) {
                activePath.insert(childId);
                std::string nextPrefix = prefix + (isLastChild ? "      " : " |    ");
                printBranchRecursive(childId, nextPrefix, todoList, expandedTasks, activePath);
                activePath.erase(childId);
            }
        }
    }
}

void TaskGraph::displayDependencyGraph(const ToDoList& todoList) const {
    if (adjacencyList.empty()) {
        std::cout << "\nNo tasks exist in the dependency graph.\n";
        return;
    }

    std::map<int, int> indegree;
    for (const std::pair<const int, std::vector<int>>& entry : adjacencyList) {
        indegree[entry.first] = 0;
    }
    for (const std::pair<const int, std::vector<int>>& entry : adjacencyList) {
        for (int dependentId : entry.second) {
            ++indegree[dependentId];
        }
    }

    std::vector<int> rootTasks;
    for (const std::pair<const int, int>& entry : indegree) {
        if (entry.second == 0) {
            rootTasks.push_back(entry.first);
        }
    }

    std::cout << "\n========== TASK DEPENDENCY GRAPH ==========\n";

    std::set<int> expandedTasks;
    for (std::size_t index = 0; index < rootTasks.size(); ++index) {
        int rootId = rootTasks[index];
        const Task* rootTask = todoList.findTaskById(rootId);
        std::string rootName = (rootTask != nullptr) ? rootTask->getName() : "Unknown Task";
        const std::vector<int>& dependents = adjacencyList.at(rootId);

        if (dependents.empty()) {
            std::cout << "[" << rootId << "] " << rootName << " (No dependencies)\n";
            expandedTasks.insert(rootId);
        }
        else {
            std::cout << "[" << rootId << "] " << rootName << "\n";
            expandedTasks.insert(rootId);
            std::set<int> activePath;
            activePath.insert(rootId);
            printBranchRecursive(rootId, "", todoList, expandedTasks, activePath);
        }

        if (index + 1 < rootTasks.size()) {
            std::cout << "\n";
        }
    }
}
