#ifndef RECURRING_TASK_H
#define RECURRING_TASK_H

#include "Task.h"

// Derived class - demonstrates Inheritance & Polymorphism
class RecurringTask : public Task {
public:
    enum class Frequency { DAILY, WEEKLY, MONTHLY };

private:
    Frequency frequency;
    int recurrenceCount; // How many times it has recurred

public:
    RecurringTask(int id, const std::string& title, const std::string& desc,
                  int priority, const std::string& deadline,
                  Frequency frequency);

    ~RecurringTask() override;

    // Polymorphic overrides
    void execute() override;
    void display() const override;
    std::string getType() const override;
    std::string serialize() const override;

    Frequency getFrequency() const;
    int getRecurrenceCount() const;
    std::string frequencyToString() const;
    static Frequency stringToFrequency(const std::string& s);
};

#endif // RECURRING_TASK_H