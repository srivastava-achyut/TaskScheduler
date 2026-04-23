# Task Scheduler GUI (C++)

This project now includes a native Windows GUI version:

- Source: `src/GuiMain.cpp`
- Output: `TaskSchedulerGUI.exe`

## Build

Use either:

```bat
build_gui.bat
```

or:

```bat
g++ -std=c++14 -Iinclude src\Task.cpp src\OneTimeTask.cpp src\RecurringTask.cpp src\FileHandler.cpp src\Scheduler.cpp src\GuiMain.cpp -mwindows -o TaskSchedulerGUI.exe
```

## Run

```bat
TaskSchedulerGUI.exe
```

## GUI Features

- View all tasks in a list
- Add one-time or recurring tasks
- Mark selected task as done
- Remove selected task
- Execute next task by priority
- Execute all pending tasks
- Update daily progress percentage for selected task
- Save tasks to `data/tasks.txt`

The original CLI entry point (`src/Main.cpp`) is unchanged.
