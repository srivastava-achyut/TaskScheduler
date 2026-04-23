#include "Task.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>

namespace {
bool isValidDateFormat(const std::string& date) {
    if (date.size() != 10) {
        return false;
    }
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) {
            if (date[i] != '-') {
                return false;
            }
        } else if (!std::isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }
    return true;
}
}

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

bool Task::updateDailyProgress(const std::string& date, int percentage) {
    if (!isValidDateFormat(date)) {
        return false;
    }

    // Keep progress in valid range.
    percentage = std::max(0, std::min(100, percentage));
    dailyProgress[date] = percentage;
    return true;
}

int Task::getDailyProgress(const std::string& date) const {
    auto it = dailyProgress.find(date);
    if (it == dailyProgress.end()) {
        return -1;
    }
    return it->second;
}

void Task::displayDailyProgress() const {
    if (dailyProgress.empty()) {
        std::cout << "  Daily %      : No daily progress recorded\n";
        return;
    }

    std::vector<std::pair<std::string, int>> entries(dailyProgress.begin(), dailyProgress.end());
    std::sort(entries.begin(), entries.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    std::cout << "  Daily %      :\n";
    for (const auto& entry : entries) {
        std::cout << "    - " << entry.first << " : " << entry.second << "%\n";
    }
}

std::string Task::serializeDailyProgress() const {
    if (dailyProgress.empty()) {
        return "";
    }

    std::vector<std::pair<std::string, int>> entries(dailyProgress.begin(), dailyProgress.end());
    std::sort(entries.begin(), entries.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    std::ostringstream oss;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (i > 0) {
            oss << ";";
        }
        oss << entries[i].first << "=" << entries[i].second;
    }
    return oss.str();
}

void Task::deserializeDailyProgress(const std::string& data) {
    dailyProgress.clear();
    if (data.empty()) {
        return;
    }

    std::stringstream ss(data);
    std::string token;
    while (std::getline(ss, token, ';')) {
        auto pos = token.find('=');
        if (pos == std::string::npos) {
            continue;
        }
        std::string date = token.substr(0, pos);
        std::string value = token.substr(pos + 1);
        if (date.empty() || value.empty()) {
            continue;
        }
        try {
            int percentage = std::stoi(value);
            percentage = std::max(0, std::min(100, percentage));
            dailyProgress[date] = percentage;
        } catch (...) {
            // Skip malformed entries.
        }
    }
}

bool Task::operator<(const Task& other) const {
    return priority < other.priority;
}
