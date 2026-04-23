#include "OneTimeTask.h"
#include <iostream>

OneTimeTask::OneTimeTask(int id, const std::string& title, const std::string& desc,
                         int priority, const std::string& deadline,
                         const std::string& executionTime)
    : Task(id, title, desc, priority, deadline), executionTime(executionTime) {}

OneTimeTask::~OneTimeTask() {}

void OneTimeTask::execute() {
    if (completed) {
        std::cout << "[Already Done] Task: " << title << "\n";
        return;
    }
    std::cout << "[Executing OneTimeTask] " << title << "\n";
    std::cout << "  Description : " << description << "\n";
    std::cout << "  Scheduled At: " << executionTime << "\n";
    markCompleted();
    std::cout << "  Status      : COMPLETED\n";
}

void OneTimeTask::display() const {
    std::cout << "-----------------------------\n";
    std::cout << "  [ONE-TIME TASK]\n";
    std::cout << "  ID          : " << id << "\n";
    std::cout << "  Title       : " << title << "\n";
    std::cout << "  Description : " << description << "\n";
    std::cout << "  Priority    : " << priority << "/5\n";
    std::cout << "  Deadline    : " << deadline << "\n";
    std::cout << "  Execute At  : " << executionTime << "\n";
    std::cout << "  Status      : " << (completed ? "Completed" : "Pending") << "\n";
    displayDailyProgress();
    std::cout << "-----------------------------\n";
}

std::string OneTimeTask::getType() const { return "OneTime"; }

std::string OneTimeTask::serialize() const {
    // Format: type|id|title|desc|priority|deadline|completed|executionTime|dailyProgress
    return "OneTime|" + std::to_string(id) + "|" + title + "|" +
           description + "|" + std::to_string(priority) + "|" +
           deadline + "|" + (completed ? "1" : "0") + "|" + executionTime + "|" +
           serializeDailyProgress();
}

std::string OneTimeTask::getExecutionTime() const { return executionTime; }
