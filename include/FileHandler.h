#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <string>
#include <vector>
#include <memory>
#include "Task.h"

// Utility class for persistent file storage
class FileHandler {
public:
    static void saveTasks(const std::string& filename,
                          const std::vector<std::shared_ptr<Task>>& tasks);

    static std::vector<std::shared_ptr<Task>> loadTasks(const std::string& filename);
};

#endif // FILE_HANDLER_H