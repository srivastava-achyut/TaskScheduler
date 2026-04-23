#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <queue>
#include <unordered_map>
#include <memory>
#include <string>
#include "Task.h"

// Comparator for priority_queue (higher priority number = higher urgency)
struct TaskComparator {
    bool operator()(const std::shared_ptr<Task>& a, const std::shared_ptr<Task>& b) const {
        return a->getPriority() < b->getPriority(); // max-heap
    }
};

// Scheduler class - demonstrates Composition & Singleton Pattern
class Scheduler {
private:
    // Singleton: private constructor
    Scheduler();

    static Scheduler* instance;

    // STL containers for task management
    std::vector<std::shared_ptr<Task>> allTasks;
    std::priority_queue<std::shared_ptr<Task>,
                        std::vector<std::shared_ptr<Task>>,
                        TaskComparator> taskQueue;
    std::unordered_map<int, std::shared_ptr<Task>> taskMap; // id -> task

    int nextId;
    const std::string dataFile = "data/tasks.txt";

    void rebuildQueue();

public:
    // Singleton accessor
    static Scheduler* getInstance();

    // Destructor
    ~Scheduler();

    // Task management
    void addTask(std::shared_ptr<Task> task);
    void removeTask(int id);
    void editTask(int id);
    void markTaskDone(int id);
    void updateTaskDailyProgress(int id, const std::string& date, int percentage);
    void displayTaskDailyProgress(int id) const;

    // Display
    void displayAllTasks() const;
    void displayByPriority();
    void displayCompleted() const;
    void displayPending() const;

    // Execution
    void executeNext();
    void executeAll();

    // File handling
    void saveToFile() const;
    void loadFromFile();

    // Read-only accessors for GUI and integrations
    const std::vector<std::shared_ptr<Task>>& getAllTasks() const;
    std::shared_ptr<Task> findTaskById(int id) const;

    // ID generator
    int generateId();
};

#endif // SCHEDULER_H
