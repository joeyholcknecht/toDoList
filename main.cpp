#include "Task.h"
#include "TaskGraph.h"
#include "ToDoList.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

std::string trimWhitespace(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

bool readLineFromConsole(const std::string& prompt, std::string& output) {
    std::cout << prompt;
    if (!std::getline(std::cin, output)) {
        return false;
    }
    return true;
}

bool parseStrictInt(const std::string& text, int& outValue) {
    std::string trimmed = trimWhitespace(text);
    if (trimmed.empty()) {
        return false;
    }

    std::size_t index = 0;
    bool isNegative = false;
    if (trimmed[index] == '+' || trimmed[index] == '-') {
        isNegative = (trimmed[index] == '-');
        ++index;
    }
    if (index == trimmed.size()) {
        return false;
    }

    long long accumulator = 0;
    for (; index < trimmed.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(trimmed[index]))) {
            return false;
        }
        accumulator = accumulator * 10 + (trimmed[index] - '0');
        if (!isNegative && accumulator > std::numeric_limits<int>::max()) {
            return false;
        }
        if (isNegative && -accumulator < std::numeric_limits<int>::min()) {
            return false;
        }
    }

    outValue = static_cast<int>(isNegative ? -accumulator : accumulator);
    return true;
}

bool readIntInRange(const std::string& prompt, int minValue, int maxValue, int& outValue) {
    std::string input;
    while (true) {
        if (!readLineFromConsole(prompt, input)) {
            return false;
        }
        int parsedValue = 0;
        if (parseStrictInt(input, parsedValue) && parsedValue >= minValue && parsedValue <= maxValue) {
            outValue = parsedValue;
            return true;
        }
        std::cout << "Invalid input. Please enter a number between " << minValue << " and " << maxValue << ".\n";
    }
}

bool readTaskId(const std::string& prompt, int& outTaskId) {
    std::string input;
    while (true) {
        if (!readLineFromConsole(prompt, input)) {
            return false;
        }
        int parsedId = 0;
        if (parseStrictInt(input, parsedId) && parsedId > 0) {
            outTaskId = parsedId;
            return true;
        }
        std::cout << "Invalid task ID. Please enter a positive integer.\n";
    }
}

bool readNonEmptyString(const std::string& prompt, const std::string& errorMessage, std::string& outValue) {
    std::string input;
    while (true) {
        if (!readLineFromConsole(prompt, input)) {
            return false;
        }
        std::string trimmed = trimWhitespace(input);
        if (!trimmed.empty()) {
            outValue = trimmed;
            return true;
        }
        std::cout << errorMessage << "\n";
    }
}

bool readStatus(TaskStatus& outStatus) {
    std::cout << "Select status:\n";
    std::cout << "  1. Not Started\n";
    std::cout << "  2. In Progress\n";
    std::cout << "  3. Completed\n";

    int selection = 0;
    if (!readIntInRange("Enter status choice (1-3): ", 1, 3, selection)) {
        return false;
    }

    if (selection == 1) {
        outStatus = TaskStatus::NotStarted;
    }
    else if (selection == 2) {
        outStatus = TaskStatus::InProgress;
    }
    else {
        outStatus = TaskStatus::Completed;
    }
    return true;
}

bool readValidDate(const std::string& prompt, std::string& outDate) {
    std::string input;
    while (true) {
        if (!readLineFromConsole(prompt, input)) {
            return false;
        }
        std::string trimmed = trimWhitespace(input);
        if (Task::isValidDate(trimmed)) {
            outDate = trimmed;
            return true;
        }
        std::cout << "Invalid date. Please use YYYY-MM-DD format with a valid calendar date.\n";
    }
}

bool readConfirmation(const std::string& prompt, bool& confirmed) {
    std::string input;
    while (true) {
        if (!readLineFromConsole(prompt, input)) {
            return false;
        }
        std::string trimmed = trimWhitespace(input);
        for (char& character : trimmed) {
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
        }
        if (trimmed == "y" || trimmed == "yes") {
            confirmed = true;
            return true;
        }
        if (trimmed == "n" || trimmed == "no") {
            confirmed = false;
            return true;
        }
        std::cout << "Please enter y (yes) or n (no).\n";
    }
}

void displayMainMenu() {
    std::cout << "\n========================================\n";
    std::cout << "           TO-DO LIST MANAGER\n";
    std::cout << "========================================\n";
    std::cout << "1. Display To-Do List\n";
    std::cout << "2. Add Task\n";
    std::cout << "3. Modify Task\n";
    std::cout << "4. Delete Task\n";
    std::cout << "5. Sort Tasks\n";
    std::cout << "6. Manage Task Dependencies\n";
    std::cout << "7. View Dependency Graph\n";
    std::cout << "8. View Task Completion Order\n";
    std::cout << "9. Exit\n";
    std::cout << "========================================\n";
}

bool promptAndCreateTask(ToDoList& todoList, TaskGraph& taskGraph, int& outAssignedId) {
    outAssignedId = 0;

    std::string name;
    if (!readNonEmptyString("Enter task name: ", "Task name cannot be empty.", name)) {
        return false;
    }

    std::string description;
    if (!readLineFromConsole("Enter task description (optional): ", description)) {
        return false;
    }
    description = trimWhitespace(description);

    TaskStatus status = TaskStatus::NotStarted;
    if (!readStatus(status)) {
        return false;
    }

    std::string dueDate;
    if (!readValidDate("Enter due date (YYYY-MM-DD): ", dueDate)) {
        return false;
    }

    std::cout << "\nReview New Task:\n";
    std::cout << "  Name:        " << name << "\n";
    std::cout << "  Description: " << (description.empty() ? "(None)" : description) << "\n";
    std::cout << "  Status:      " << Task::statusToString(status) << "\n";
    std::cout << "  Due Date:    " << dueDate << "\n";

    bool confirmed = false;
    if (!readConfirmation("Confirm adding this task? (y/n): ", confirmed)) {
        return false;
    }

    if (!confirmed) {
        std::cout << "Task addition canceled.\n";
        return true;
    }

    outAssignedId = todoList.addTask(name, description, status, dueDate);
    taskGraph.addTaskVertex(outAssignedId);
    std::cout << "Task [" << outAssignedId << "] \"" << name << "\" added successfully.\n";
    return true;
}

bool handleAddTask(ToDoList& todoList, TaskGraph& taskGraph) {
    std::cout << "\n========== ADD TASK ==========\n";
    int assignedId = 0;
    return promptAndCreateTask(todoList, taskGraph, assignedId);
}

bool handleModifyTask(ToDoList& todoList, const TaskGraph& taskGraph) {
    if (todoList.isEmpty()) {
        std::cout << "\nYour to-do list is empty. There are no tasks to modify.\n";
        return true;
    }

    todoList.displayTaskSummaryList();

    int taskId = 0;
    if (!readTaskId("Enter the ID of the task to modify: ", taskId)) {
        return false;
    }

    Task* targetTask = todoList.findTaskById(taskId);
    if (targetTask == nullptr) {
        std::cout << "Error: No task found with ID " << taskId << ".\n";
        return true;
    }

    std::string pendingName = targetTask->getName();
    std::string pendingDescription = targetTask->getDescription();
    TaskStatus pendingStatus = targetTask->getStatus();
    std::string pendingDueDate = targetTask->getDueDate();

    std::cout << "\nEditing Task [" << taskId << "]. Press Enter to keep an existing value.\n";

    std::string newNameInput;
    if (!readLineFromConsole("New name [" + targetTask->getName() + "]: ", newNameInput)) {
        return false;
    }
    std::string trimmedName = trimWhitespace(newNameInput);
    if (!trimmedName.empty()) {
        pendingName = trimmedName;
    }

    std::string newDescInput;
    if (!readLineFromConsole("New description [" + targetTask->getDescription() + "]: ", newDescInput)) {
        return false;
    }
    if (!newDescInput.empty()) {
        pendingDescription = trimWhitespace(newDescInput);
    }

    std::cout << "Current status: " << targetTask->getStatusString() << "\n";
    std::cout << "Select new status (or press Enter to keep current):\n";
    std::cout << "  1. Not Started\n";
    std::cout << "  2. In Progress\n";
    std::cout << "  3. Completed\n";

    while (true) {
        std::string statusInput;
        if (!readLineFromConsole("Enter status choice (1-3 or Enter): ", statusInput)) {
            return false;
        }
        std::string trimmedStatus = trimWhitespace(statusInput);
        if (trimmedStatus.empty()) {
            break;
        }

        int statusChoice = 0;
        if (!parseStrictInt(trimmedStatus, statusChoice) || statusChoice < 1 || statusChoice > 3) {
            std::cout << "Invalid status choice. Enter 1, 2, 3, or press Enter to keep current.\n";
            continue;
        }

        if (statusChoice == 3) {
            std::vector<int> incompletePrerequisites =
                taskGraph.getIncompletePrerequisites(taskId, todoList);
            if (!incompletePrerequisites.empty()) {
                std::cout << "Cannot mark task [" << taskId << "] as Completed.\n";
                std::cout << "The following prerequisite task(s) must be completed first:\n";
                for (int prereqId : incompletePrerequisites) {
                    const Task* prereqTask = todoList.findTaskById(prereqId);
                    if (prereqTask != nullptr) {
                        std::cout << "  - [" << prereqId << "] " << prereqTask->getName()
                            << " (" << prereqTask->getStatusString() << ")\n";
                    }
                }
                continue;
            }
            pendingStatus = TaskStatus::Completed;
        }
        else if (statusChoice == 2) {
            pendingStatus = TaskStatus::InProgress;
        }
        else {
            pendingStatus = TaskStatus::NotStarted;
        }
        break;
    }

    while (true) {
        std::string dateInput;
        if (!readLineFromConsole("New due date [" + targetTask->getDueDate() + "] (YYYY-MM-DD or Enter): ",
            dateInput)) {
            return false;
        }
        std::string trimmedDate = trimWhitespace(dateInput);
        if (trimmedDate.empty()) {
            break;
        }
        if (Task::isValidDate(trimmedDate)) {
            pendingDueDate = trimmedDate;
            break;
        }
        std::cout << "Invalid date. Please use YYYY-MM-DD format with a valid calendar date.\n";
    }

    std::cout << "\nReview Modified Task [" << taskId << "]:\n";
    std::cout << "  Name:        " << pendingName << "\n";
    std::cout << "  Description: " << (pendingDescription.empty() ? "(None)" : pendingDescription) << "\n";
    std::cout << "  Status:      " << Task::statusToString(pendingStatus) << "\n";
    std::cout << "  Due Date:    " << pendingDueDate << "\n";

    bool confirmed = false;
    if (!readConfirmation("Confirm modification? (y/n): ", confirmed)) {
        return false;
    }

    if (!confirmed) {
        std::cout << "Modification canceled.\n";
        return true;
    }

    targetTask->setName(pendingName);
    targetTask->setDescription(pendingDescription);
    targetTask->setStatus(pendingStatus);
    targetTask->setDueDate(pendingDueDate);

    std::cout << "Task [" << taskId << "] modified successfully.\n";
    return true;
}

bool handleDeleteTask(ToDoList& todoList, TaskGraph& taskGraph) {
    if (todoList.isEmpty()) {
        std::cout << "\nYour to-do list is empty. There are no tasks to delete.\n";
        return true;
    }

    todoList.displayTaskSummaryList();

    int taskId = 0;
    if (!readTaskId("Enter the ID of the task to delete: ", taskId)) {
        return false;
    }

    const Task* targetTask = todoList.findTaskById(taskId);
    if (targetTask == nullptr) {
        std::cout << "Error: No task found with ID " << taskId << ".\n";
        return true;
    }

    std::vector<int> prerequisites = taskGraph.getPrerequisites(taskId);
    std::vector<int> dependents = taskGraph.getDependents(taskId);
    if (!prerequisites.empty() || !dependents.empty()) {
        std::cout << "Note: Task [" << taskId << "] is connected to other tasks in the dependency graph.\n";
        std::cout << "Deleting it will automatically remove all related dependencies.\n";
    }

    bool confirmed = false;
    if (!readConfirmation("Are you sure you want to delete [" + std::to_string(taskId) + "] " +
        targetTask->getName() + "? (y/n): ",
        confirmed)) {
        return false;
    }

    if (!confirmed) {
        std::cout << "Deletion canceled.\n";
        return true;
    }

    std::string deletedName = targetTask->getName();
    todoList.removeTask(taskId);
    taskGraph.removeTaskVertex(taskId);
    std::cout << "Task [" << taskId << "] \"" << deletedName
        << "\" and all related dependencies were deleted.\n";
    return true;
}

bool handleSortTasks(ToDoList& todoList) {
    if (todoList.isEmpty()) {
        std::cout << "\nYour to-do list is empty. Add tasks before sorting.\n";
        return true;
    }

    while (true) {
        std::cout << "\n========== SORT TASKS ==========\n";
        std::cout << "1. Sort by Task Name\n";
        std::cout << "2. Sort by Status\n";
        std::cout << "3. Sort by Due Date\n";
        std::cout << "4. Return to Main Menu\n";

        int sortChoice = 0;
        if (!readIntInRange("Choose sorting method: ", 1, 4, sortChoice)) {
            return false;
        }

        if (sortChoice == 4) {
            return true;
        }

        std::cout << "Select order:\n";
        std::cout << "  1. Ascending\n";
        std::cout << "  2. Descending\n";

        int orderChoice = 0;
        if (!readIntInRange("Enter order choice (1-2): ", 1, 2, orderChoice)) {
            return false;
        }

        bool ascending = (orderChoice == 1);
        SortField selectedField = SortField::Name;
        if (sortChoice == 2) {
            selectedField = SortField::Status;
        }
        else if (sortChoice == 3) {
            selectedField = SortField::DueDate;
        }

        todoList.insertionSort(selectedField, ascending);
        std::cout << "\nTasks sorted successfully.\n";
        todoList.displayAllTasks();
    }
}

void printDependencyAddResult(int prerequisiteId, int dependentId, DependencyAddResult result) {
    if (result == DependencyAddResult::Success) {
        std::cout << "Dependency added: [" << prerequisiteId << "] -> [" << dependentId << "].\n";
    }
    else if (result == DependencyAddResult::TaskNotFound) {
        std::cout << "Error: One or both task IDs do not exist.\n";
    }
    else if (result == DependencyAddResult::SelfDependency) {
        std::cout << "Error: A task cannot depend on itself.\n";
    }
    else if (result == DependencyAddResult::DuplicateDependency) {
        std::cout << "Error: That dependency already exists.\n";
    }
    else if (result == DependencyAddResult::CycleDetected) {
        std::cout << "Error: Adding this dependency would create a circular dependency.\n";
    }
}

bool handleCreateTaskAndDependency(ToDoList& todoList, TaskGraph& taskGraph) {
    if (todoList.isEmpty()) {
        std::cout << "\nYour to-do list is currently empty.\n";
        std::cout << "Create two new tasks to link them as a dependency.\n";
        std::cout << "\n--- Create First Task ---\n";
        int firstTaskId = 0;
        if (!promptAndCreateTask(todoList, taskGraph, firstTaskId)) {
            return false;
        }
        if (firstTaskId == 0) {
            return true;
        }

        std::cout << "\n--- Create Second Task ---\n";
        int secondTaskId = 0;
        if (!promptAndCreateTask(todoList, taskGraph, secondTaskId)) {
            return false;
        }
        if (secondTaskId == 0) {
            return true;
        }

        std::cout << "\nChoose dependency direction:\n";
        std::cout << "  1. Task [" << firstTaskId << "] is prerequisite for Task [" << secondTaskId << "]\n";
        std::cout << "  2. Task [" << secondTaskId << "] is prerequisite for Task [" << firstTaskId << "]\n";

        int directionChoice = 0;
        if (!readIntInRange("Enter direction choice (1-2): ", 1, 2, directionChoice)) {
            return false;
        }

        int prerequisiteId = (directionChoice == 1) ? firstTaskId : secondTaskId;
        int dependentId = (directionChoice == 1) ? secondTaskId : firstTaskId;
        DependencyAddResult result = taskGraph.addDependency(prerequisiteId, dependentId);
        printDependencyAddResult(prerequisiteId, dependentId, result);
        return true;
    }

    std::cout << "\n--- Create New Task ---\n";
    int newTaskId = 0;
    if (!promptAndCreateTask(todoList, taskGraph, newTaskId)) {
        return false;
    }
    if (newTaskId == 0) {
        return true;
    }

    std::cout << "\nHow should the new task [" << newTaskId << "] be linked?\n";
    std::cout << "  1. New task is the prerequisite (must be completed first)\n";
    std::cout << "  2. New task is the dependent (depends on another task)\n";

    int roleChoice = 0;
    if (!readIntInRange("Enter role choice (1-2): ", 1, 2, roleChoice)) {
        return false;
    }

    std::cout << "\nSelect the other task to link with:\n";
    std::cout << "  1. Choose an existing task ID\n";
    std::cout << "  2. Create another new task\n";

    int targetSourceChoice = 0;
    if (!readIntInRange("Enter choice (1-2): ", 1, 2, targetSourceChoice)) {
        return false;
    }

    int otherTaskId = 0;
    if (targetSourceChoice == 1) {
        todoList.displayTaskSummaryList();
        if (!readTaskId("Enter the other task ID: ", otherTaskId)) {
            return false;
        }
    }
    else {
        std::cout << "\n--- Create Second New Task ---\n";
        if (!promptAndCreateTask(todoList, taskGraph, otherTaskId)) {
            return false;
        }
        if (otherTaskId == 0) {
            return true;
        }
    }

    int prerequisiteId = (roleChoice == 1) ? newTaskId : otherTaskId;
    int dependentId = (roleChoice == 1) ? otherTaskId : newTaskId;
    DependencyAddResult result = taskGraph.addDependency(prerequisiteId, dependentId);
    printDependencyAddResult(prerequisiteId, dependentId, result);
    return true;
}

bool handleManageDependencies(ToDoList& todoList, TaskGraph& taskGraph) {
    while (true) {
        std::cout << "\n====== MANAGE TASK DEPENDENCIES ======\n";
        std::cout << "1. Add a dependency between existing tasks\n";
        std::cout << "2. Create a new task and add a dependency\n";
        std::cout << "3. Remove a dependency\n";
        std::cout << "4. View dependencies for a task\n";
        std::cout << "5. Return to Main Menu\n";

        int choice = 0;
        if (!readIntInRange("Enter your choice: ", 1, 5, choice)) {
            return false;
        }

        if (choice == 5) {
            return true;
        }

        if (choice == 2) {
            if (!handleCreateTaskAndDependency(todoList, taskGraph)) {
                return false;
            }
            continue;
        }

        if (todoList.isEmpty()) {
            std::cout << "\nYour to-do list is empty. Use option 2 to create tasks and add a dependency.\n";
            continue;
        }

        todoList.displayTaskSummaryList();

        if (choice == 1) {
            int prerequisiteId = 0;
            int dependentId = 0;
            if (!readTaskId("Enter prerequisite task ID (must be completed first): ", prerequisiteId)) {
                return false;
            }
            if (!readTaskId("Enter dependent task ID (depends on prerequisite): ", dependentId)) {
                return false;
            }

            DependencyAddResult result = taskGraph.addDependency(prerequisiteId, dependentId);
            printDependencyAddResult(prerequisiteId, dependentId, result);
        }
        else if (choice == 3) {
            int prerequisiteId = 0;
            int dependentId = 0;
            if (!readTaskId("Enter prerequisite task ID: ", prerequisiteId)) {
                return false;
            }
            if (!readTaskId("Enter dependent task ID: ", dependentId)) {
                return false;
            }

            if (!todoList.taskExists(prerequisiteId) || !todoList.taskExists(dependentId)) {
                std::cout << "Error: One or both task IDs do not exist.\n";
            }
            else if (taskGraph.removeDependency(prerequisiteId, dependentId)) {
                std::cout << "Dependency removed: [" << prerequisiteId << "] -> [" << dependentId << "].\n";
            }
            else {
                std::cout << "Error: No dependency exists from [" << prerequisiteId
                    << "] to [" << dependentId << "].\n";
            }
        }
        else if (choice == 4) {
            int taskId = 0;
            if (!readTaskId("Enter task ID to view dependencies: ", taskId)) {
                return false;
            }
            taskGraph.displayTaskDependencies(taskId, todoList);
        }
    }
}

void handleViewCompletionOrder(const ToDoList& todoList, const TaskGraph& taskGraph) {
    if (todoList.isEmpty()) {
        std::cout << "\nYour to-do list is empty. Add tasks to view completion order.\n";
        return;
    }

    std::vector<int> completionOrder = taskGraph.getTopologicalOrder();
    if (completionOrder.size() != todoList.getTaskCount()) {
        std::cout << "\nError: A cycle was detected in the task dependencies. "
            << "Cannot determine a valid completion order.\n";
        return;
    }

    std::cout << "\n========== TASK COMPLETION ORDER ==========\n";
    for (std::size_t index = 0; index < completionOrder.size(); ++index) {
        const Task* task = todoList.findTaskById(completionOrder[index]);
        if (task != nullptr) {
            std::cout << (index + 1) << ". [" << task->getId() << "] " << task->getName()
                << " (" << task->getStatusString() << ")\n";
        }
    }
}

int main() {
    ToDoList todoList;
    TaskGraph taskGraph;

    bool running = true;
    while (running) {
        displayMainMenu();

        int menuChoice = 0;
        if (!readIntInRange("Enter your choice: ", 1, 9, menuChoice)) {
            break;
        }

        switch (menuChoice) {
        case 1:
            todoList.displayAllTasks();
            break;
        case 2:
            if (!handleAddTask(todoList, taskGraph)) {
                running = false;
            }
            break;
        case 3:
            if (!handleModifyTask(todoList, taskGraph)) {
                running = false;
            }
            break;
        case 4:
            if (!handleDeleteTask(todoList, taskGraph)) {
                running = false;
            }
            break;
        case 5:
            if (!handleSortTasks(todoList)) {
                running = false;
            }
            break;
        case 6:
            if (!handleManageDependencies(todoList, taskGraph)) {
                running = false;
            }
            break;
        case 7:
            taskGraph.displayDependencyGraph(todoList);
            break;
        case 8:
            handleViewCompletionOrder(todoList, taskGraph);
            break;
        case 9: {
            bool confirmExit = false;
            if (!readConfirmation("Are you sure you want to exit? (y/n): ", confirmExit)) {
                running = false;
            }
            else if (confirmExit) {
                std::cout << "Exiting To-Do List Manager. Goodbye!\n";
                running = false;
            }
            else {
                std::cout << "Exit canceled. Returning to main menu.\n";
            }
            break;
        }
        default:
            break;
        }
    }

    return 0;
}
