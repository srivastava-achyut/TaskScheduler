#include "RecurringTask.h"
#include <iostream>

RecurringTask::RecurringTask(int id, const std::string& title, const std::string& desc,
                             int priority, const std::string& deadline,
                             Frequency frequency)
    : Task(id, title, desc, priority, deadline),
      frequency(frequency), recurrenceCount(0) {}

RecurringTask::~RecurringTask() {}

void RecurringTask::execute() {
    recurrenceCount++;
    std::cout << "[Executing RecurringTask] " << title << "\n";
    std::cout << "  Description    : " << description << "\n";
    std::cout << "  Frequency      : " << frequencyToString() << "\n";
    std::cout << "  Times Executed : " << recurrenceCount << "\n";
    std::cout << "  (Task remains active for future recurrences)\n";
}

void RecurringTask::display() const {
    std::cout << "-----------------------------\n";
    std::cout << "  [RECURRING TASK]\n";
    std::cout << "  ID          : " << id << "\n";
    std::cout << "  Title       : " << title << "\n";
    std::cout << "  Description : " << description << "\n";
    std::cout << "  Priority    : " << priority << "/5\n";
    std::cout << "  Deadline    : " << deadline << "\n";
    std::cout << "  Frequency   : " << frequencyToString() << "\n";
    std::cout << "  Executions  : " << recurrenceCount << "\n";
    std::cout << "  Status      : " << (completed ? "Completed" : "Active") << "\n";
    displayDailyProgress();
    std::cout << "-----------------------------\n";
}

std::string RecurringTask::getType() const { return "Recurring"; }

std::string RecurringTask::frequencyToString() const {
    switch (frequency) {
        case Frequency::DAILY:   return "Daily";
        case Frequency::WEEKLY:  return "Weekly";
        case Frequency::MONTHLY: return "Monthly";
        default:                 return "Unknown";
    }
}

RecurringTask::Frequency RecurringTask::stringToFrequency(const std::string& s) {
    if (s == "Daily")   return Frequency::DAILY;
    if (s == "Weekly")  return Frequency::WEEKLY;
    if (s == "Monthly") return Frequency::MONTHLY;
    return Frequency::DAILY;
}

std::string RecurringTask::serialize() const {
    // Format: type|id|title|desc|priority|deadline|completed|frequency|recurrenceCount|dailyProgress
    return "Recurring|" + std::to_string(id) + "|" + title + "|" +
           description + "|" + std::to_string(priority) + "|" +
           deadline + "|" + (completed ? "1" : "0") + "|" +
           frequencyToString() + "|" + std::to_string(recurrenceCount) + "|" +
           serializeDailyProgress();
}

RecurringTask::Frequency RecurringTask::getFrequency() const { return frequency; }
int RecurringTask::getRecurrenceCount() const { return recurrenceCount; }
