#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>
#include <unordered_map>

// Abstract Base Class - demonstrates Abstraction & Encapsulation
class Task {
protected:
    int id;
    std::string title;
    std::string description;
    int priority;       // 1 (low) to 5 (high)
    std::string deadline;
    bool completed;
    std::unordered_map<std::string, int> dailyProgress; // yyyy-mm-dd -> percentage (0-100)

public:
    // Constructor
    Task(int id, const std::string& title, const std::string& desc,
         int priority, const std::string& deadline);

    // Virtual Destructor - prevents memory leaks in polymorphic deletion
    virtual ~Task();

    // Pure Virtual Functions - enforces abstraction
    virtual void execute() = 0;
    virtual void display() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string serialize() const = 0;

    // Getters (Encapsulation - public interface to private data)
    int getId() const;
    std::string getTitle() const;
    std::string getDescription() const;
    int getPriority() const;
    std::string getDeadline() const;
    bool isCompleted() const;

    // Setters
    void setTitle(const std::string& title);
    void setDescription(const std::string& desc);
    void setPriority(int priority);
    void setDeadline(const std::string& deadline);
    void markCompleted();
    bool updateDailyProgress(const std::string& date, int percentage);
    int getDailyProgress(const std::string& date) const;
    void displayDailyProgress() const;
    std::string serializeDailyProgress() const;
    void deserializeDailyProgress(const std::string& data);

    // Operator overload for priority_queue comparison
    bool operator<(const Task& other) const;
};

#endif // TASK_H
