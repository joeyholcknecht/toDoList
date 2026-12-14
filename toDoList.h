#ifndef TODOLIST_H
#define TODOLIST_H

#include "Task.h"
#include <cstddef>
#include <string>
#include <vector>

enum class SortField {
    Name,
    Status,
    DueDate
};

class Project {
private:
    int id;
    std::string name;
    std::string description;
    std::vector<int> taskIds;

public:
    Project();
    Project(int projectId,
        const std::string& projectName,
        const std::string& projectDescription,
        const std::vector<int>& initialTaskIds);

    int getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<int>& getTaskIds() const;

    bool hasTaskId(int taskId) const;
    bool addTaskId(int taskId);
    bool removeTaskId(int taskId);
    bool isEmpty() const;
};

class ToDoList {
private:
    // Dynamic array (vector) storing all tasks
    std::vector<Task> tasks;
    int nextTaskId;
    std::vector<Project> projects;
    int nextProjectId;

    static std::string toLowerCase(const std::string& text);
    static bool shouldComeBefore(const Task& leftTask,
        const Task& rightTask,
        SortField field,
        bool ascending);

public:
    ToDoList();

    int addTask(const std::string& name,
        const std::string& description,
        TaskStatus status,
        const std::string& dueDate);
    bool removeTask(int taskId);
    bool taskExists(int taskId) const;
    Task* findTaskById(int taskId);
    const Task* findTaskById(int taskId) const;

    bool isEmpty() const;
    std::size_t getTaskCount() const;
    const std::vector<Task>& getTasks() const;

    void displayAllTasks() const;
    void displayTaskSummaryList() const;

    void insertionSort(SortField field, bool ascending);

    int addProject(const std::string& name,
        const std::string& description,
        const std::vector<int>& taskIds);
    bool removeProject(int projectId);
    bool hasProjects() const;
    Project* findProjectById(int projectId);
    const Project* findProjectById(int projectId) const;
    std::vector<std::string> removeTaskFromAllProjects(int taskId);
    void displayAllProjects() const;
    void displayProjectSummaryList() const;
};

#endif
