#include <iostream>
#include <memory>
#include <string>
#include <limits>
#include "Scheduler.h"
#include "OneTimeTask.h"
#include "RecurringTask.h"

void printMenu() {
    std::cout << "\n=============================\n";
    std::cout << "   OOP Task Scheduler Menu\n";
    std::cout << "=============================\n";
    std::cout << " 1. Add One-Time Task\n";
    std::cout << " 2. Add Recurring Task\n";
    std::cout << " 3. View All Tasks\n";
    std::cout << " 4. View Pending Tasks\n";
    std::cout << " 5. View Completed Tasks\n";
    std::cout << " 6. View Tasks by Priority\n";
    std::cout << " 7. Execute Next (Highest Priority)\n";
    std::cout << " 8. Execute All Tasks\n";
    std::cout << " 9. Mark Task as Done\n";
    std::cout << "10. Edit Task\n";
    std::cout << "11. Remove Task\n";
    std::cout << "12. Update Task Daily Progress (%)\n";
    std::cout << "13. View Task Daily Progress\n";
    std::cout << "14. Save & Exit\n";
    std::cout << "=============================\n";
    std::cout << "Enter choice: ";
}

void addOneTimeTask(Scheduler* scheduler) {
    std::string title, desc, deadline, execTime;
    int priority;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Title: ";
    std::getline(std::cin, title);

    std::cout << "Description: ";
    std::getline(std::cin, desc);

    std::cout << "Priority (1-5): ";
    std::cin >> priority;

    std::cin.ignore();
    std::cout << "Deadline (e.g. 2025-12-31): ";
    std::getline(std::cin, deadline);

    std::cout << "Execution Time (e.g. 09:00 AM): ";
    std::getline(std::cin, execTime);

    int id = scheduler->generateId();
    auto task = std::make_shared<OneTimeTask>(id, title, desc, priority, deadline, execTime);
    scheduler->addTask(task);
}

void addRecurringTask(Scheduler* scheduler) {
    std::string title, desc, deadline;
    int priority, freqChoice;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Title: ";
    std::getline(std::cin, title);

    std::cout << "Description: ";
    std::getline(std::cin, desc);

    std::cout << "Priority (1-5): ";
    std::cin >> priority;

    std::cin.ignore();
    std::cout << "Deadline (e.g. 2025-12-31): ";
    std::getline(std::cin, deadline);

    std::cout << "Frequency (1=Daily, 2=Weekly, 3=Monthly): ";
    std::cin >> freqChoice;

    RecurringTask::Frequency freq = RecurringTask::Frequency::DAILY;
    if (freqChoice == 2) freq = RecurringTask::Frequency::WEEKLY;
    else if (freqChoice == 3) freq = RecurringTask::Frequency::MONTHLY;

    int id = scheduler->generateId();
    auto task = std::make_shared<RecurringTask>(id, title, desc, priority, deadline, freq);
    scheduler->addTask(task);
}

void updateTaskProgress(Scheduler* scheduler) {
    int id, percentage;
    std::string date;

    std::cout << "Enter Task ID: ";
    std::cin >> id;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter date (YYYY-MM-DD): ";
    std::getline(std::cin, date);

    std::cout << "Enter completion percentage (0-100): ";
    std::cin >> percentage;

    scheduler->updateTaskDailyProgress(id, date, percentage);
}

void viewTaskProgress(Scheduler* scheduler) {
    int id;
    std::cout << "Enter Task ID: ";
    std::cin >> id;
    scheduler->displayTaskDailyProgress(id);
}

int main() {
    std::cout << "=============================================\n";
    std::cout << "  Welcome to OOP-Based Task Scheduler (C++)\n";
    std::cout << "=============================================\n";

    Scheduler* scheduler = Scheduler::getInstance();

    int choice;
    do {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                addOneTimeTask(scheduler);
                break;
            case 2:
                addRecurringTask(scheduler);
                break;
            case 3:
                scheduler->displayAllTasks();
                break;
            case 4:
                scheduler->displayPending();
                break;
            case 5:
                scheduler->displayCompleted();
                break;
            case 6:
                scheduler->displayByPriority();
                break;
            case 7:
                scheduler->executeNext();
                break;
            case 8:
                scheduler->executeAll();
                break;
            case 9: {
                int id;
                std::cout << "Enter Task ID to mark done: ";
                std::cin >> id;
                scheduler->markTaskDone(id);
                break;
            }
            case 10: {
                int id;
                std::cout << "Enter Task ID to edit: ";
                std::cin >> id;
                scheduler->editTask(id);
                break;
            }
            case 11: {
                int id;
                std::cout << "Enter Task ID to remove: ";
                std::cin >> id;
                scheduler->removeTask(id);
                break;
            }
            case 12:
                updateTaskProgress(scheduler);
                break;
            case 13:
                viewTaskProgress(scheduler);
                break;
            case 14:
                scheduler->saveToFile();
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 14);

    delete scheduler;
    return 0;
}
