#ifndef TASK_H
#define TASK_H

#include <string>

enum class TaskStatus {
    NotStarted = 0,
    InProgress = 1,
    Completed = 2
};

class Task {
private:
    int id;
    std::string name;
    std::string description;
    TaskStatus status;
    std::string dueDate;

public:
    Task();
    Task(int taskId,
        const std::string& taskName,
        const std::string& taskDescription,
        TaskStatus taskStatus,
        const std::string& taskDueDate);

    int getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    TaskStatus getStatus() const;
    std::string getStatusString() const;
    int getStatusRank() const;
    const std::string& getDueDate() const;

    void setName(const std::string& newName);
    void setDescription(const std::string& newDescription);
    void setStatus(TaskStatus newStatus);
    void setDueDate(const std::string& newDueDate);

    void display() const;

    static std::string statusToString(TaskStatus statusValue);
    static bool isLeapYear(int year);
    static int getDaysInMonth(int year, int month);
    static bool isValidDate(const std::string& dateText);
};

#endif
