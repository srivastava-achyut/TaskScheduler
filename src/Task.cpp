#include "Task.h"

Task::Task(int id, const std::string& title, const std::string& desc,
           int priority, const std::string& deadline)
    : id(id), title(title), description(desc),
      priority(priority), deadline(deadline), completed(false) {}

Task::~Task() {}

// --- Getters ---
int Task::getId() const { return id; }
std::string Task::getTitle() const { return title; }
std::string Task::getDescription() const { return description; }
int Task::getPriority() const { return priority; }
std::string Task::getDeadline() const { return deadline; }
bool Task::isCompleted() const { return completed; }

// --- Setters ---
void Task::setTitle(const std::string& t) { title = t; }
void Task::setDescription(const std::string& d) { description = d; }
void Task::setPriority(int p) {
    if (p >= 1 && p <= 5) priority = p;
    else std::cerr << "Priority must be between 1 and 5.\n";
}
void Task::setDeadline(const std::string& d) { deadline = d; }
void Task::markCompleted() { completed = true; }

bool Task::operator<(const Task& other) const {
    return priority < other.priority;
}