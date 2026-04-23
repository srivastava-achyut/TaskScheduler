#include "FileHandler.h"
#include "OneTimeTask.h"
#include "RecurringTask.h"
#include <fstream>
#include <sstream>
#include <iostream>

void FileHandler::saveTasks(const std::string& filename,
                             const std::vector<std::shared_ptr<Task>>& tasks) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "[Error] Could not open file for saving: " << filename << "\n";
        return;
    }
    for (const auto& task : tasks) {
        outFile << task->serialize() << "\n";
    }
    outFile.close();
    std::cout << "[File] Tasks saved to " << filename << "\n";
}

std::vector<std::shared_ptr<Task>> FileHandler::loadTasks(const std::string& filename) {
    std::vector<std::shared_ptr<Task>> tasks;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "[File] No existing data found. Starting fresh.\n";
        return tasks;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string token;
        std::vector<std::string> parts;

        while (std::getline(ss, token, '|')) {
            parts.push_back(token);
        }

        if (parts.empty()) continue;

        std::string type = parts[0];

        try {
            if (type == "OneTime" && parts.size() >= 8) {
                int id       = std::stoi(parts[1]);
                std::string title  = parts[2];
                std::string desc   = parts[3];
                int priority = std::stoi(parts[4]);
                std::string dl     = parts[5];
                bool done    = (parts[6] == "1");
                std::string execTime = parts[7];

                auto task = std::make_shared<OneTimeTask>(id, title, desc, priority, dl, execTime);
                if (done) task->markCompleted();
                if (parts.size() >= 9) {
                    task->deserializeDailyProgress(parts[8]);
                }
                tasks.push_back(task);

            } else if (type == "Recurring" && parts.size() >= 9) {
                int id       = std::stoi(parts[1]);
                std::string title  = parts[2];
                std::string desc   = parts[3];
                int priority = std::stoi(parts[4]);
                std::string dl     = parts[5];
                bool done    = (parts[6] == "1");
                auto freq    = RecurringTask::stringToFrequency(parts[7]);

                auto task = std::make_shared<RecurringTask>(id, title, desc, priority, dl, freq);
                if (done) task->markCompleted();
                if (parts.size() >= 10) {
                    task->deserializeDailyProgress(parts[9]);
                }
                tasks.push_back(task);
            }
        } catch (...) {
            std::cerr << "[File] Skipping malformed line: " << line << "\n";
        }
    }

    inFile.close();
    std::cout << "[File] Loaded " << tasks.size() << " task(s) from " << filename << "\n";
    return tasks;
}
