#ifndef ONE_TIME_TASK_H
#define ONE_TIME_TASK_H

#include "Task.h"

// Derived class - demonstrates Inheritance & Polymorphism
class OneTimeTask : public Task {
private:
    std::string executionTime;

public:
    OneTimeTask(int id, const std::string& title, const std::string& desc,
                int priority, const std::string& deadline,
                const std::string& executionTime);

    ~OneTimeTask() override;

    // Polymorphic overrides
    void execute() override;
    void display() const override;
    std::string getType() const override;
    std::string serialize() const override;

    std::string getExecutionTime() const;
};

#endif // ONE_TIME_TASK_H