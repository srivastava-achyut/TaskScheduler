#include "Scheduler.h"
#include "OneTimeTask.h"
#include "RecurringTask.h"
#include "FileHandler.h"
#include <iostream>
#include <limits>
#include <algorithm>

// Singleton instance initialization
Scheduler* Scheduler::instance = nullptr;

Scheduler::Scheduler() : nextId(1) {
    loadFromFile();
}

Scheduler::~Scheduler() {
    saveToFile();
}

// Singleton accessor
Scheduler* Scheduler::getInstance() {
    if (!instance) {
        instance = new Scheduler();
    }
    return instance;
}

int Scheduler::generateId() {
    return nextId++;
}

void Scheduler::rebuildQueue() {
    // Clear and rebuild priority queue from allTasks
    while (!taskQueue.empty()) taskQueue.pop();
    for (const auto& task : allTasks) {
        if (!task->isCompleted()) {
            taskQueue.push(task);
        }
    }
}

void Scheduler::addTask(std::shared_ptr<Task> task) {
    allTasks.push_back(task);
    taskMap[task->getId()] = task;
    if (!task->isCompleted()) {
        taskQueue.push(task);
    }
    std::cout << "[Scheduler] Task added: " << task->getTitle() << " (ID: " << task->getId() << ")\n";
}

void Scheduler::removeTask(int id) {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        std::cout << "[Error] Task with ID " << id << " not found.\n";
        return;
    }
    taskMap.erase(it);
    allTasks.erase(std::remove_if(allTasks.begin(), allTasks.end(),
        [id](const std::shared_ptr<Task>& t) { return t->getId() == id; }),
        allTasks.end());
    rebuildQueue();
    std::cout << "[Scheduler] Task ID " << id << " removed.\n";
}

void Scheduler::editTask(int id) {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        std::cout << "[Error] Task with ID " << id << " not found.\n";
        return;
    }
    auto& task = it->second;
    std::cout << "Editing Task ID: " << id << "\n";
    task->display();

    std::string input;
    std::cout << "New title (press Enter to skip): ";
    std::cin.ignore();
    std::getline(std::cin, input);
    if (!input.empty()) task->setTitle(input);

    std::cout << "New description (press Enter to skip): ";
    std::getline(std::cin, input);
    if (!input.empty()) task->setDescription(input);

    std::cout << "New priority 1-5 (0 to skip): ";
    int p;
    std::cin >> p;
    if (p >= 1 && p <= 5) task->setPriority(p);

    std::cout << "New deadline (press Enter to skip): ";
    std::cin.ignore();
    std::getline(std::cin, input);
    if (!input.empty()) task->setDeadline(input);

    rebuildQueue();
    std::cout << "[Scheduler] Task ID " << id << " updated.\n";
}

void Scheduler::markTaskDone(int id) {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        std::cout << "[Error] Task with ID " << id << " not found.\n";
        return;
    }
    it->second->markCompleted();
    rebuildQueue();
    std::cout << "[Scheduler] Task ID " << id << " marked as completed.\n";
}

void Scheduler::updateTaskDailyProgress(int id, const std::string& date, int percentage) {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        std::cout << "[Error] Task with ID " << id << " not found.\n";
        return;
    }

    if (!it->second->updateDailyProgress(date, percentage)) {
        std::cout << "[Error] Invalid date. Use format YYYY-MM-DD.\n";
        return;
    }

    std::cout << "[Scheduler] Task ID " << id << " progress on " << date
              << " set to " << std::max(0, std::min(100, percentage)) << "%.\n";
}

void Scheduler::displayTaskDailyProgress(int id) const {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        std::cout << "[Error] Task with ID " << id << " not found.\n";
        return;
    }

    std::cout << "\n===== DAILY PROGRESS =====\n";
    std::cout << "Task ID: " << id << " | " << it->second->getTitle() << "\n";
    it->second->displayDailyProgress();
}

void Scheduler::displayAllTasks() const {
    if (allTasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }
    std::cout << "\n===== ALL TASKS =====\n";
    for (const auto& task : allTasks) {
        task->display();
    }
}

void Scheduler::displayByPriority() {
    if (allTasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }
    std::cout << "\n===== TASKS BY PRIORITY (Highest First) =====\n";
    // Copy queue to not destroy the original
    auto tempQueue = taskQueue;
    while (!tempQueue.empty()) {
        tempQueue.top()->display();
        tempQueue.pop();
    }
}

void Scheduler::displayCompleted() const {
    std::cout << "\n===== COMPLETED TASKS =====\n";
    bool found = false;
    for (const auto& task : allTasks) {
        if (task->isCompleted()) { task->display(); found = true; }
    }
    if (!found) std::cout << "No completed tasks.\n";
}

void Scheduler::displayPending() const {
    std::cout << "\n===== PENDING TASKS =====\n";
    bool found = false;
    for (const auto& task : allTasks) {
        if (!task->isCompleted()) { task->display(); found = true; }
    }
    if (!found) std::cout << "No pending tasks.\n";
}

void Scheduler::executeNext() {
    if (taskQueue.empty()) {
        std::cout << "[Scheduler] No pending tasks to execute.\n";
        return;
    }
    auto task = taskQueue.top();
    taskQueue.pop();
    std::cout << "\n[Scheduler] Executing highest priority task...\n";
    task->execute();
    rebuildQueue();
}

void Scheduler::executeAll() {
    if (taskQueue.empty()) {
        std::cout << "[Scheduler] No pending tasks to execute.\n";
        return;
    }
    std::cout << "\n[Scheduler] Executing ALL pending tasks...\n";
    while (!taskQueue.empty()) {
        auto task = taskQueue.top();
        taskQueue.pop();
        task->execute();
        std::cout << "\n";
    }
    rebuildQueue();
}

void Scheduler::saveToFile() const {
    FileHandler::saveTasks(dataFile, allTasks);
}

void Scheduler::loadFromFile() {
    auto tasks = FileHandler::loadTasks(dataFile);
    for (auto& task : tasks) {
        allTasks.push_back(task);
        taskMap[task->getId()] = task;
        if (!task->isCompleted()) taskQueue.push(task);
        // Update nextId to avoid ID collision
        if (task->getId() >= nextId) nextId = task->getId() + 1;
    }
}

const std::vector<std::shared_ptr<Task>>& Scheduler::getAllTasks() const {
    return allTasks;
}

std::shared_ptr<Task> Scheduler::findTaskById(int id) const {
    auto it = taskMap.find(id);
    if (it == taskMap.end()) {
        return nullptr;
    }
    return it->second;
}
