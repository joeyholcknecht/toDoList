#include "ToDoList.h"
#include <cctype>
#include <iostream>

Project::Project() : id(0), name(""), description("") {
}

Project::Project(int projectId,
    const std::string& projectName,
    const std::string& projectDescription,
    const std::vector<int>& initialTaskIds)
    : id(projectId),
    name(projectName),
    description(projectDescription),
    taskIds(initialTaskIds) {
}

int Project::getId() const {
    return id;
}

const std::string& Project::getName() const {
    return name;
}

const std::string& Project::getDescription() const {
    return description;
}

const std::vector<int>& Project::getTaskIds() const {
    return taskIds;
}

bool Project::hasTaskId(int taskId) const {
    for (int existingId : taskIds) {
        if (existingId == taskId) {
            return true;
        }
    }
    return false;
}

bool Project::addTaskId(int taskId) {
    if (hasTaskId(taskId)) {
        return false;
    }
    taskIds.push_back(taskId);
    return true;
}

bool Project::removeTaskId(int taskId) {
    for (std::vector<int>::iterator iterator = taskIds.begin(); iterator != taskIds.end(); ++iterator) {
        if (*iterator == taskId) {
            taskIds.erase(iterator);
            return true;
        }
    }
    return false;
}

bool Project::isEmpty() const {
    return taskIds.empty();
}

ToDoList::ToDoList() : nextTaskId(1), nextProjectId(1) {
}

std::string ToDoList::toLowerCase(const std::string& text) {
    std::string lowered = text;
    for (char& character : lowered) {
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }
    return lowered;
}

bool ToDoList::shouldComeBefore(const Task& leftTask,
    const Task& rightTask,
    SortField field,
    bool ascending) {
    if (field == SortField::Name) {
        std::string leftName = toLowerCase(leftTask.getName());
        std::string rightName = toLowerCase(rightTask.getName());
        if (leftName == rightName) {
            return false;
        }
        return ascending ? (leftName < rightName) : (leftName > rightName);
    }

    if (field == SortField::Status) {
        int leftRank = leftTask.getStatusRank();
        int rightRank = rightTask.getStatusRank();
        if (leftRank == rightRank) {
            return false;
        }
        return ascending ? (leftRank < rightRank) : (leftRank > rightRank);
    }

    const std::string& leftDate = leftTask.getDueDate();
    const std::string& rightDate = rightTask.getDueDate();
    if (leftDate == rightDate) {
        return false;
    }
    return ascending ? (leftDate < rightDate) : (leftDate > rightDate);
}

int ToDoList::addTask(const std::string& name,
    const std::string& description,
    TaskStatus status,
    const std::string& dueDate) {
    int assignedId = nextTaskId;
    ++nextTaskId;
    tasks.emplace_back(assignedId, name, description, status, dueDate);
    return assignedId;
}

bool ToDoList::removeTask(int taskId) {
    for (std::vector<Task>::iterator iterator = tasks.begin(); iterator != tasks.end(); ++iterator) {
        if (iterator->getId() == taskId) {
            tasks.erase(iterator);
            return true;
        }
    }
    return false;
}

bool ToDoList::taskExists(int taskId) const {
    return findTaskById(taskId) != nullptr;
}

// Linear search for a task by ID
Task* ToDoList::findTaskById(int taskId) {
    for (Task& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

const Task* ToDoList::findTaskById(int taskId) const {
    for (const Task& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

bool ToDoList::isEmpty() const {
    return tasks.empty();
}

std::size_t ToDoList::getTaskCount() const {
    return tasks.size();
}

const std::vector<Task>& ToDoList::getTasks() const {
    return tasks;
}

void ToDoList::displayAllTasks() const {
    if (tasks.empty()) {
        std::cout << "\nYour to-do list is currently empty.\n";
        return;
    }

    std::cout << "\n============== TO-DO LIST ==============\n";
    for (std::size_t index = 0; index < tasks.size(); ++index) {
        tasks[index].display();
        if (index + 1 < tasks.size()) {
            std::cout << "----------------------------------------\n";
        }
    }
    std::cout << "========================================\n";
}

void ToDoList::displayTaskSummaryList() const {
    if (tasks.empty()) {
        std::cout << "\nYour to-do list is currently empty.\n";
        return;
    }

    std::cout << "\nAvailable Tasks:\n";
    for (const Task& task : tasks) {
        std::cout << "  [" << task.getId() << "] " << task.getName()
            << " | Status: " << task.getStatusString()
            << " | Due: " << task.getDueDate() << "\n";
    }
}

// Insertion Sort
void ToDoList::insertionSort(SortField field, bool ascending) {
    for (std::size_t currentIndex = 1; currentIndex < tasks.size(); ++currentIndex) {
        Task keyTask = tasks[currentIndex];
        std::size_t insertPosition = currentIndex;

        while (insertPosition > 0 &&
            shouldComeBefore(keyTask, tasks[insertPosition - 1], field, ascending)) {
            tasks[insertPosition] = tasks[insertPosition - 1];
            --insertPosition;
        }
        tasks[insertPosition] = keyTask;
    }
}

int ToDoList::addProject(const std::string& name,
    const std::string& description,
    const std::vector<int>& taskIds) {
    if (taskIds.empty()) {
        return 0;
    }
    int assignedId = nextProjectId;
    ++nextProjectId;
    projects.emplace_back(assignedId, name, description, taskIds);
    return assignedId;
}

bool ToDoList::removeProject(int projectId) {
    for (std::vector<Project>::iterator iterator = projects.begin();
        iterator != projects.end();
        ++iterator) {
        if (iterator->getId() == projectId) {
            projects.erase(iterator);
            return true;
        }
    }
    return false;
}

bool ToDoList::hasProjects() const {
    return !projects.empty();
}

Project* ToDoList::findProjectById(int projectId) {
    for (Project& project : projects) {
        if (project.getId() == projectId) {
            return &project;
        }
    }
    return nullptr;
}

const Project* ToDoList::findProjectById(int projectId) const {
    for (const Project& project : projects) {
        if (project.getId() == projectId) {
            return &project;
        }
    }
    return nullptr;
}

std::vector<std::string> ToDoList::removeTaskFromAllProjects(int taskId) {
    std::vector<std::string> removedProjectNames;
    for (std::vector<Project>::iterator iterator = projects.begin(); iterator != projects.end(); ) {
        iterator->removeTaskId(taskId);
        if (iterator->isEmpty()) {
            removedProjectNames.push_back(iterator->getName());
            iterator = projects.erase(iterator);
        }
        else {
            ++iterator;
        }
    }
    return removedProjectNames;
}

void ToDoList::displayAllProjects() const {
    if (projects.empty()) {
        std::cout << "\nNo projects have been created yet.\n";
        return;
    }

    std::cout << "\n=============== PROJECTS ===============\n";
    for (std::size_t index = 0; index < projects.size(); ++index) {
        const Project& project = projects[index];
        std::cout << "Project ID:  " << project.getId() << "\n";
        std::cout << "Name:        " << project.getName() << "\n";
        std::cout << "Description: " << (project.getDescription().empty() ? "(None)" : project.getDescription()) << "\n";
        std::cout << "Tasks:\n";
        for (int taskId : project.getTaskIds()) {
            const Task* task = findTaskById(taskId);
            if (task != nullptr) {
                std::cout << "  - [" << task->getId() << "] " << task->getName()
                    << " (" << task->getStatusString() << ")\n";
            }
        }
        if (index + 1 < projects.size()) {
            std::cout << "----------------------------------------\n";
        }
    }
    std::cout << "========================================\n";
}

void ToDoList::displayProjectSummaryList() const {
    if (projects.empty()) {
        std::cout << "\nNo projects have been created yet.\n";
        return;
    }

    std::cout << "\nAvailable Projects:\n";
    for (const Project& project : projects) {
        std::cout << "  [" << project.getId() << "] " << project.getName()
            << " (" << project.getTaskIds().size() << " task(s))\n";
    }
}
