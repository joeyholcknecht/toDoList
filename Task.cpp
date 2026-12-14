#include "Task.h"
#include <cctype>
#include <iostream>

Task::Task()
    : id(0), name(""), description(""), status(TaskStatus::NotStarted), dueDate("1970-01-01") {
}

Task::Task(int taskId,
    const std::string& taskName,
    const std::string& taskDescription,
    TaskStatus taskStatus,
    const std::string& taskDueDate)
    : id(taskId),
    name(taskName),
    description(taskDescription),
    status(taskStatus),
    dueDate(taskDueDate) {
}

int Task::getId() const {
    return id;
}

const std::string& Task::getName() const {
    return name;
}

const std::string& Task::getDescription() const {
    return description;
}

TaskStatus Task::getStatus() const {
    return status;
}

std::string Task::getStatusString() const {
    return statusToString(status);
}

int Task::getStatusRank() const {
    return static_cast<int>(status);
}

const std::string& Task::getDueDate() const {
    return dueDate;
}

void Task::setName(const std::string& newName) {
    name = newName;
}

void Task::setDescription(const std::string& newDescription) {
    description = newDescription;
}

void Task::setStatus(TaskStatus newStatus) {
    status = newStatus;
}

void Task::setDueDate(const std::string& newDueDate) {
    dueDate = newDueDate;
}

void Task::display() const {
    std::cout << "ID:          " << id << "\n";
    std::cout << "Name:        " << name << "\n";
    std::cout << "Description: " << (description.empty() ? "(None)" : description) << "\n";
    std::cout << "Status:      " << getStatusString() << "\n";
    std::cout << "Due Date:    " << dueDate << "\n";
}

std::string Task::statusToString(TaskStatus statusValue) {
    switch (statusValue) {
    case TaskStatus::NotStarted:
        return "Not Started";
    case TaskStatus::InProgress:
        return "In Progress";
    case TaskStatus::Completed:
        return "Completed";
    }
    return "Not Started";
}

bool Task::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Task::getDaysInMonth(int year, int month) {
    switch (month) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        return isLeapYear(year) ? 29 : 28;
    default:
        return 0;
    }
}

bool Task::isValidDate(const std::string& dateText) {
    if (dateText.size() != 10) {
        return false;
    }
    if (dateText[4] != '-' || dateText[7] != '-') {
        return false;
    }
    for (std::size_t index = 0; index < dateText.size(); ++index) {
        if (index == 4 || index == 7) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(dateText[index]))) {
            return false;
        }
    }

    int year = std::stoi(dateText.substr(0, 4));
    int month = std::stoi(dateText.substr(5, 2));
    int day = std::stoi(dateText.substr(8, 2));

    if (year < 1900 || year > 9999) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }

    int maxDays = getDaysInMonth(year, month);
    return day >= 1 && day <= maxDays;
}
