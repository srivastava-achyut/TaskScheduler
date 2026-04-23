@echo off
setlocal

g++ -std=c++14 -Iinclude ^
  src\Task.cpp ^
  src\OneTimeTask.cpp ^
  src\RecurringTask.cpp ^
  src\FileHandler.cpp ^
  src\Scheduler.cpp ^
  src\GuiMain.cpp ^
  -mwindows ^
  -o TaskSchedulerGUI.exe

if errorlevel 1 (
  echo Build failed.
  exit /b 1
)

echo Build successful: TaskSchedulerGUI.exe
endlocal
