# TASK SCHEDULER PROJECT REPORT

**Project Title:** OOP-Based Task Scheduler with Daily Progress Tracking  
**Technology Stack:** C++ (OOP), STL, File-Based Persistence  
**Prepared For:** Academic Project Submission  
**Prepared By:** Student Team  
**Date:** April 20, 2026

---

## TABLE OF CONTENTS

1. ABSTRACT  
2. PROBLEM STATEMENT  
3. OBJECTIVE  
4. SYSTEM ARCHITECTURE  
5. ALGORITHM  
6. FLOWCHART  
7. REQUIREMENTS TO ACCOMPLISH THIS PROJECT  
8. CONCLUSION

---

## 1. ABSTRACT

Task management is a critical requirement for students, professionals, and organizations. People often create personal to-do lists, event reminders, recurring responsibilities, and deadline-based plans, yet many users fail to follow a consistent tracking method because existing systems are either too complex or not aligned with practical day-to-day workflow. This project presents an OOP-based Task Scheduler implemented in C++, designed to solve this challenge with a simple command-line interface while applying core software engineering principles.

The Task Scheduler supports two major categories of tasks: one-time tasks and recurring tasks. One-time tasks are scheduled for a specific execution time and are automatically marked complete after execution. Recurring tasks are designed for repeated responsibilities and can be configured by frequency. The system allows users to add, edit, remove, prioritize, view, execute, and persist tasks using a structured approach. It uses STL containers for efficient management, polymorphism for extensibility, and singleton-based scheduling to maintain centralized control.

An important enhancement introduced in this version is daily completion-percentage tracking for each task. Instead of only binary status (pending/completed), users can now record how much of a task is completed on any given date in percentage form. This significantly improves progress visibility for long-running tasks, especially daily, monthly, and yearly planning contexts where gradual completion matters more than instant completion. Daily progress records are stored persistently and displayed whenever required, enabling transparent monitoring and historical review.

The architecture separates concerns into classes such as `Task`, `OneTimeTask`, `RecurringTask`, `Scheduler`, and `FileHandler`. This modular design ensures maintainability, readability, and easy future expansion. The system demonstrates practical implementation of abstraction, encapsulation, inheritance, polymorphism, composition, and data persistence, making it a strong academic model for object-oriented software development.

From an implementation perspective, the project balances simplicity and functional utility. It does not require external databases or frameworks, making it easy to run in constrained environments. Despite this lightweight setup, it still offers robust task lifecycle operations and data durability. The report details the problem context, objectives, architecture, core algorithms, flowchart logic, implementation requirements, and final conclusions.

This project is suitable as both an educational OOP demonstration and a practical utility tool. It can be expanded with GUI support, notifications, analytics dashboards, cloud sync, and role-based collaboration, but even in its current form it provides a useful and structured solution to real-world scheduling and progress-tracking problems.

---

## 2. PROBLEM STATEMENT

In modern personal and academic life, people handle a mix of responsibilities: assignment submissions, revision schedules, utility bill reminders, health goals, project milestones, and periodic maintenance tasks. The problem is not only remembering tasks but also managing priority, recurrence, and progress over time. Many individuals either forget tasks or fail to maintain momentum because they cannot see measurable day-wise advancement.

Traditional paper-based to-do lists are simple but limited. They usually cannot handle automated recurrence, sorted priority execution, or historical storage. On the other hand, many commercial software tools include advanced features but are often too heavy for basic users, require internet connectivity, or involve subscription models. For educational use, there is also a need for a clean implementation that clearly demonstrates object-oriented design patterns and data structures.

The core problem addressed in this project is:

1. How to design a lightweight task scheduler that supports both one-time and recurring tasks.
2. How to prioritize pending tasks and execute them in urgency order.
3. How to persist task data across sessions without database dependency.
4. How to record and view task completion at a day-wise percentage level instead of only binary done/not done.
5. How to implement the complete system in C++ while demonstrating OOP principles in a clear, maintainable architecture.

### Existing Gaps Identified

The following key limitations were observed in basic task tracking workflows:

1. No unified handling of one-time and recurring tasks.
2. No priority-aware queue for choosing the next task to execute.
3. No durable storage for task recovery after application exit.
4. Lack of partial completion tracking for long-duration tasks.
5. No organized architecture to support future extension.

### Why Daily Percentage Tracking Was Needed

A major real-world gap is that many tasks are not completed in one go. Consider examples:

1. Assignment work may progress from 20% to 40% to 90% over multiple days.
2. Fitness or reading goals are gradual and need incremental tracking.
3. Monthly or yearly responsibilities require regular updates, not a single completion event.

If a scheduler only supports final completion status, users lose visibility into actual effort. This affects planning quality, motivation, and accountability. Therefore, the project introduces a day-wise progress mechanism where each task can store progress percentages by date (`YYYY-MM-DD -> 0..100`). This turns the scheduler into a progress-aware planning tool.

### Scope of the Problem

The project targets an offline, single-user, command-line task management scenario. It does not include cloud sync, multi-user collaboration, push notifications, or machine-learning-based planning. The goal is to build a reliable core engine that can later be extended.

Thus, the problem statement can be formally summarized as:

**Design and implement an object-oriented C++ task scheduling system that manages one-time and recurring tasks with priority-driven execution, persistent storage, and day-wise percentage-based progress tracking in a lightweight, maintainable architecture.**

---

## 3. OBJECTIVE

The primary objective of this project is to create a robust, modular, and easy-to-use task management system using C++ and object-oriented programming concepts.

### Primary Objectives

1. Implement a command-line Task Scheduler that supports creation and management of tasks.
2. Support two task categories:
   1. One-time tasks with specific execution time.
   2. Recurring tasks with configurable frequency.
3. Allow operations such as add, edit, remove, mark done, view pending/completed, and execute tasks.
4. Prioritize task handling using a priority queue so urgent tasks are addressed first.
5. Persist all task data to file and reload on startup.
6. Add daily completion-percentage functionality so users can store and inspect progress per date.

### Technical Objectives

1. Demonstrate abstraction through an abstract base class (`Task`).
2. Demonstrate encapsulation through controlled access to class attributes.
3. Demonstrate inheritance using specialized task classes (`OneTimeTask`, `RecurringTask`).
4. Demonstrate polymorphism through virtual function overrides (`execute`, `display`, `serialize`, etc.).
5. Demonstrate composition and centralized orchestration in `Scheduler`.
6. Demonstrate structured persistence with serializable records and resilient parsing logic.

### Functional Objectives

1. Ensure task IDs are unique and generated automatically.
2. Provide clean menu-driven interaction for user operations.
3. Display tasks in different filtered views: all, pending, completed, and priority sorted.
4. Maintain recurrence behavior without incorrectly deleting recurring tasks after execution.
5. Capture daily progress in percentage form and display progress history in sorted date order.
6. Preserve backward compatibility with previously saved records where progress field may not exist.

### Quality Objectives

1. Keep architecture readable and logically layered for educational understanding.
2. Keep runtime and memory overhead low using STL and in-memory structures.
3. Provide graceful error handling for invalid IDs and malformed stored records.
4. Make future enhancement feasible without full redesign.

### Learning Objectives

1. Apply real-world OOP design to a practical application.
2. Integrate multiple C++ concepts including smart pointers, STL containers, and file I/O.
3. Understand data serialization/deserialization trade-offs.
4. Build confidence in extending an existing project with a new feature (daily progress).

By achieving these objectives, the project serves both as a practical scheduler and as a strong demonstration of software design and implementation skills expected in academic and professional environments.

---

## 4. SYSTEM ARCHITECTURE

The system follows a layered, class-based architecture where each component has a focused responsibility. The design is centered on object-oriented modularity and runtime polymorphism.

### 4.1 Architectural Overview

At a high level, the architecture includes:

1. **User Interaction Layer**
   1. Menu-driven CLI in `Main.cpp`.
   2. Collects user input and triggers scheduler operations.
2. **Task Management Layer**
   1. `Scheduler` class as the central coordinator.
   2. Manages collections, IDs, execution flow, and persistence calls.
3. **Domain Model Layer**
   1. `Task` abstract base class for common attributes and behaviors.
   2. `OneTimeTask` and `RecurringTask` derived classes for specialized behavior.
4. **Persistence Layer**
   1. `FileHandler` utility for load/save.
   2. Text-based serialization format for task durability.

### 4.2 Core Classes and Responsibilities

#### A. `Task` (Abstract Base Class)

Common state and behavior shared by all task types:

1. Fields: `id`, `title`, `description`, `priority`, `deadline`, `completed`.
2. New field: `dailyProgress` map for date-wise completion percentages.
3. Abstract methods: `execute()`, `display()`, `getType()`, `serialize()`.
4. Concrete utilities:
   1. Getters and setters.
   2. `markCompleted()`.
   3. Daily progress APIs:
      1. `updateDailyProgress(date, percentage)`.
      2. `getDailyProgress(date)`.
      3. `displayDailyProgress()`.
      4. `serializeDailyProgress()`.
      5. `deserializeDailyProgress(data)`.

Design impact:

1. Base class centralizes shared logic.
2. Any future task type automatically inherits progress functionality.

#### B. `OneTimeTask` (Derived Class)

Represents tasks executed once:

1. Additional field: `executionTime`.
2. `execute()` marks task completed after execution.
3. `display()` prints one-time task details plus daily progress history.
4. `serialize()` stores type-specific fields and progress data.

#### C. `RecurringTask` (Derived Class)

Represents repeated tasks:

1. Additional fields:
   1. `frequency` (`DAILY`, `WEEKLY`, `MONTHLY`).
   2. `recurrenceCount`.
2. `execute()` increments recurrence count without forcing completion.
3. `display()` prints recurrence details plus daily progress.
4. `serialize()` stores recurrence metadata and progress data.

#### D. `Scheduler` (Singleton Controller)

Central business logic manager:

1. Stores all tasks (`vector`).
2. Maintains priority execution queue (`priority_queue` with comparator).
3. Provides ID-based fast lookup (`unordered_map`).
4. Exposes operations:
   1. Add/remove/edit tasks.
   2. Mark done.
   3. Display variants.
   4. Execute next/all.
   5. Save/load.
   6. Update/view daily progress by task ID.

Why singleton:

1. Ensures one consistent scheduling state.
2. Prevents duplicated conflicting instances.

#### E. `FileHandler` (Persistence Utility)

Handles storage responsibilities:

1. Saves serialized tasks line by line.
2. Loads lines, tokenizes by delimiter, reconstructs objects.
3. Supports backward compatibility:
   1. Old records without progress still load.
   2. New records include optional progress token.

### 4.3 Data Structures Used

1. `std::vector<std::shared_ptr<Task>> allTasks`
   1. Maintains full task list for traversal and display.
2. `std::priority_queue<std::shared_ptr<Task>, ...> taskQueue`
   1. Maintains urgency ordering by priority.
3. `std::unordered_map<int, std::shared_ptr<Task>> taskMap`
   1. Enables O(1)-average ID lookup.
4. `std::unordered_map<std::string, int> dailyProgress`
   1. Stores per-date completion percentage for each task.

### 4.4 Persistence Format

The project uses `|` separated serialized strings.

Example patterns:

1. One-time task:
   1. `OneTime|id|title|desc|priority|deadline|completed|executionTime|dailyProgress`
2. Recurring task:
   1. `Recurring|id|title|desc|priority|deadline|completed|frequency|recurrenceCount|dailyProgress`

`dailyProgress` representation:

1. `2026-04-20=55;2026-04-21=70;2026-04-22=90`

Advantages:

1. Human-readable and debug-friendly.
2. No database dependency.
3. Easy to parse and extend.

### 4.5 Architectural Strengths

1. Clear separation of concerns.
2. Easy feature extension in model and scheduler layers.
3. Efficient task operations via STL containers.
4. Strong educational value for OOP demonstration.
5. Backward-compatible persistence evolution.

### 4.6 Limitations of Current Architecture

1. Text serialization may break if user-provided strings contain delimiter characters.
2. No schema versioning mechanism yet.
3. No concurrency control (single-threaded use assumed).
4. No notification engine.
5. No calendar-based visualization.

These limitations are acceptable for current project scope and can be addressed in future versions.

---

## 5. ALGORITHM

This section explains the key algorithms used in the scheduler.

### 5.1 Task Addition Algorithm

**Purpose:** Add a newly created task into all management structures.

**Steps:**

1. Receive task object from menu layer.
2. Push task into `allTasks`.
3. Insert mapping `taskMap[id] = task`.
4. If not completed, push into `taskQueue`.
5. Print confirmation.

**Complexity:**

1. Vector push: O(1) amortized.
2. Map insert: O(1) average.
3. Priority queue push: O(log n).
4. Overall: O(log n).

### 5.2 Task Removal Algorithm

**Purpose:** Remove task by ID from all structures.

**Steps:**

1. Validate ID existence in `taskMap`.
2. Remove from `taskMap`.
3. Remove matching element from `allTasks` using erase-remove idiom.
4. Rebuild `taskQueue` from remaining pending tasks.
5. Print status.

**Complexity:**

1. Map lookup/remove: O(1) average.
2. Vector remove scan: O(n).
3. Queue rebuild: O(n log n).

### 5.3 Edit Task Algorithm

**Purpose:** Modify mutable attributes of an existing task.

**Steps:**

1. Lookup task by ID in `taskMap`.
2. Prompt user for optional new values.
3. Apply setters for non-empty/valid inputs.
4. Rebuild queue to reflect changed priority.
5. Print update status.

**Complexity:** O(n log n) due to queue rebuild.

### 5.4 Execute Next Task Algorithm

**Purpose:** Run the highest-priority pending task.

**Steps:**

1. Check if `taskQueue` is empty.
2. Pop top task.
3. Call virtual `execute()` (runtime polymorphism).
4. Rebuild queue:
   1. One-time completed tasks are excluded.
   2. Active recurring tasks remain eligible.

**Complexity:** O(log n) for pop plus rebuild cost O(n log n) in current implementation.

### 5.5 Execute All Pending Tasks Algorithm

**Purpose:** Execute all tasks currently pending.

**Steps:**

1. While queue not empty:
   1. Pop top.
   2. Execute task.
2. Rebuild queue afterward.

**Complexity:** O(n log n) for queue operations and rebuild.

### 5.6 Save Tasks Algorithm

**Purpose:** Persist current state to file.

**Steps:**

1. Open data file in output mode.
2. For each task in `allTasks`:
   1. Call polymorphic `serialize()`.
   2. Write one line per task.
3. Close file.

**Complexity:** O(n).

### 5.7 Load Tasks Algorithm

**Purpose:** Restore task objects from storage.

**Steps:**

1. Open data file.
2. For each non-empty line:
   1. Split by `|`.
   2. Detect type token.
   3. Construct `OneTimeTask` or `RecurringTask`.
   4. Apply completion status.
   5. If progress token exists, parse and load daily progress.
3. Insert loaded task into in-memory containers.
4. Update `nextId` to avoid collision.

**Complexity:** O(n * k), where `k` is token parse cost per line.

### 5.8 Daily Progress Update Algorithm

**Purpose:** Record or replace completion percentage for a task on a given date.

**Input:** `taskId`, `date`, `percentage`.

**Steps:**

1. Validate task exists.
2. Validate date format `YYYY-MM-DD`.
3. Clamp percentage into `[0, 100]`.
4. Store as `dailyProgress[date] = percentage`.
5. Print success message.

**Complexity:** O(1) average for map insertion.

### 5.9 Daily Progress Serialization Algorithm

**Purpose:** Persist daily progress map in a compact text token.

**Steps:**

1. Copy map entries to list.
2. Sort by date string.
3. Join entries using `;` delimiter and `=` assignment:
   1. `date=percent;date=percent`.
4. Return serialized token.

**Complexity:** O(m log m) where `m` is number of date entries for that task.

### 5.10 Pseudocode

```text
Algorithm UPDATE_DAILY_PROGRESS(taskId, date, percentage):
    if taskId not in taskMap:
        print "Task not found"
        return

    if date format is invalid:
        print "Invalid date format"
        return

    if percentage < 0:
        percentage = 0
    if percentage > 100:
        percentage = 100

    task = taskMap[taskId]
    task.dailyProgress[date] = percentage
    print "Progress updated successfully"
```

```text
Algorithm LOAD_TASKS_FROM_FILE(filename):
    tasks = empty list
    for each line in filename:
        tokens = split(line, '|')
        if tokens[0] == "OneTime":
            create OneTimeTask from fixed tokens
            if progress token exists:
                deserialize progress map
            append task
        else if tokens[0] == "Recurring":
            create RecurringTask from fixed tokens
            if progress token exists:
                deserialize progress map
            append task
    return tasks
```

---

## 6. FLOWCHART

This section represents the overall system flow from launch to exit.

### 6.1 Textual Flow Description

1. Start application.
2. Initialize scheduler singleton.
3. Load existing tasks from file.
4. Display main menu.
5. Read user choice.
6. Execute corresponding operation:
   1. Add one-time task.
   2. Add recurring task.
   3. View tasks.
   4. Execute tasks.
   5. Mark done/edit/remove.
   6. Update daily progress.
   7. View daily progress.
7. Repeat menu until user exits.
8. Save tasks to file.
9. End application.

### 6.2 Mermaid Flowchart

```mermaid
flowchart TD
    A["Start Program"] --> B["Initialize Scheduler Singleton"]
    B --> C["Load Tasks From data/tasks.txt"]
    C --> D["Display Menu"]
    D --> E{"User Choice"}

    E -->|1| F["Add One-Time Task"]
    E -->|2| G["Add Recurring Task"]
    E -->|3| H["Display All Tasks"]
    E -->|4| I["Display Pending Tasks"]
    E -->|5| J["Display Completed Tasks"]
    E -->|6| K["Display by Priority"]
    E -->|7| L["Execute Next Task"]
    E -->|8| M["Execute All Tasks"]
    E -->|9| N["Mark Task Done"]
    E -->|10| O["Edit Task"]
    E -->|11| P["Remove Task"]
    E -->|12| Q["Update Daily Progress %"]
    E -->|13| R["View Task Daily Progress"]
    E -->|14| S["Save Tasks"]

    F --> D
    G --> D
    H --> D
    I --> D
    J --> D
    K --> D
    L --> D
    M --> D
    N --> D
    O --> D
    P --> D
    Q --> D
    R --> D
    S --> T["Exit Program"]
```

### 6.3 Daily Progress Sub-Flow

```mermaid
flowchart TD
    A["Select 'Update Daily Progress'"] --> B["Input Task ID"]
    B --> C{"Task Exists?"}
    C -->|No| D["Show Error and Return"]
    C -->|Yes| E["Input Date (YYYY-MM-DD)"]
    E --> F{"Valid Date Format?"}
    F -->|No| D
    F -->|Yes| G["Input Percentage"]
    G --> H["Clamp Percentage to 0-100"]
    H --> I["Save in Task.dailyProgress[date]"]
    I --> J["Show Success Message"]
    J --> K["Return to Main Menu"]
```

---

## 7. REQUIREMENTS TO ACCOMPLISH THIS PROJECT

This section lists all required components for design, development, build, and execution.

### 7.1 Functional Requirements

The system must:

1. Allow creation of one-time tasks.
2. Allow creation of recurring tasks with frequency type.
3. Generate unique task IDs automatically.
4. Support viewing tasks by status and priority.
5. Support task editing and deletion by ID.
6. Support execution of one task or all pending tasks.
7. Mark tasks as completed manually.
8. Persist task records between sessions.
9. Record daily progress percentage for any task.
10. Show per-task daily progress history.

### 7.2 Non-Functional Requirements

1. **Usability:** Menu-driven and easy to understand for beginners.
2. **Performance:** Fast operations for moderate task volumes.
3. **Reliability:** Proper handling of invalid IDs and malformed file entries.
4. **Maintainability:** Modular classes with focused responsibilities.
5. **Portability:** Runs in standard C++ toolchains without external service dependency.
6. **Scalability (basic):** Suitable for small-to-medium personal task datasets.

### 7.3 Software Requirements

1. Operating system: Windows/Linux/macOS (any platform with C++ compiler support).
2. Compiler: `g++` (MinGW/GCC) or any C++11+ compatible compiler.
3. Build command example:
   1. `g++ -std=c++14 -Iinclude src/*.cpp -o TaskScheduler.exe`
4. Text editor/IDE:
   1. Visual Studio Code (recommended).
   2. Any C++ IDE (Code::Blocks, CLion, Visual Studio).

### 7.4 Hardware Requirements

1. Processor: Dual-core or above.
2. RAM: 2 GB minimum, 4 GB recommended.
3. Storage: Less than 100 MB for source and executable.
4. No GPU or specialized hardware required.

### 7.5 Programming and Design Requirements

1. Strong understanding of OOP concepts:
   1. Class design.
   2. Virtual functions.
   3. Inheritance hierarchy.
2. STL knowledge:
   1. `vector`.
   2. `priority_queue`.
   3. `unordered_map`.
3. File I/O:
   1. Stream handling (`ifstream`, `ofstream`).
   2. Token parsing with delimiters.
4. Memory management:
   1. Smart pointers (`std::shared_ptr`) for safe polymorphic storage.

### 7.6 Data and Storage Requirements

1. Task records stored in plain text (`data/tasks.txt`).
2. Each task saved as one serialized line.
3. Progress data encoded compactly in last field.
4. Parsing logic tolerant to missing optional progress field.

### 7.7 Testing Requirements

To validate correctness, the following test categories are required:

1. **Unit-like functional checks**
   1. Add one-time task and verify fields.
   2. Add recurring task and verify frequency.
   3. Update progress and verify retrieval.
2. **Integration checks**
   1. Save then reload and verify task integrity.
   2. Execute tasks and verify status transitions.
3. **Negative checks**
   1. Invalid task ID in edit/remove/progress update.
   2. Invalid date format in progress update.
4. **Regression checks**
   1. Load older files that do not include progress token.

### 7.8 Team and Process Requirements

For academic team execution:

1. Requirement gathering and feature scope definition.
2. Class diagram and interface design.
3. Implementation split by module.
4. Code integration and compile checks.
5. Functional testing and bug fixing.
6. Documentation and report preparation.

### 7.9 Future Requirement Extensions

The following can be added in next versions:

1. Yearly recurrence type.
2. Calendar-based date validation.
3. Notification alerts.
4. Graphical interface.
5. Analytics dashboard for trend lines from daily percentages.
6. User accounts and cloud sync.

---

## 8. CONCLUSION

The Task Scheduler project successfully delivers a structured and practical task management system using C++ and object-oriented design principles. It demonstrates how fundamental software engineering concepts can be translated into a real, usable application with clear architecture and maintainable code organization.

The system supports core scheduling operations including task creation, update, deletion, execution, priority sorting, and status-based views. It introduces a proper distinction between one-time tasks and recurring tasks, enabling behavior that better matches real-world needs. Persistent storage ensures that tasks are not lost when the application closes, making the scheduler viable for regular use rather than just demonstration.

A major achievement in this project is the integration of day-wise completion percentage tracking. This feature elevates the scheduler from a binary checklist into a progress-aware planning utility. Users can now measure incremental advancement over multiple days, which is especially valuable for monthly and yearly goals where completion is gradual. Progress data is stored and recovered robustly, and the interface enables direct update and inspection through menu options.

From an academic perspective, the project effectively demonstrates abstraction, encapsulation, inheritance, polymorphism, and composition. It also applies STL containers strategically for both performance and clarity. The codebase remains modular and extensible, allowing new features to be added with minimal disruption.

The project does have natural scope limitations, including text-based storage, command-line interface constraints, and absence of advanced notification or multi-user support. However, these do not reduce its educational or functional value. Instead, they provide a clear path for iterative enhancement.

In conclusion, this project fulfills its stated objectives and provides a strong foundation for both academic evaluation and practical extension. It proves that even with lightweight tools and no external frameworks, a well-designed OOP system can deliver meaningful real-world functionality. The implemented daily progress feature further strengthens the solution by aligning it with realistic task completion behavior and continuous performance tracking.

---

## APPENDIX (OPTIONAL FOR SUBMISSION)

### A. Suggested Viva Questions

1. Why did you choose an abstract base class for tasks?
2. How does polymorphism help in this project?
3. Why was `priority_queue` chosen for execution order?
4. How is backward compatibility handled during file parsing?
5. What is the benefit of daily percentage tracking over a completed flag?

### B. Suggested Future Work Section

1. Add yearly frequency type and custom recurrence rules.
2. Add overdue detection and alerting.
3. Introduce command-line argument mode and batch execution.
4. Add export to CSV/PDF reports.
5. Integrate charting for daily progress trends.
