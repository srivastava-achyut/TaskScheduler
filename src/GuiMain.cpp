#define UNICODE
#define _UNICODE

#include <windows.h>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "Scheduler.h"
#include "OneTimeTask.h"
#include "RecurringTask.h"

namespace {

enum ControlId {
    IDC_TASK_LIST = 1001,
    IDC_TITLE_EDIT,
    IDC_DESC_EDIT,
    IDC_DEADLINE_EDIT,
    IDC_EXEC_TIME_EDIT,
    IDC_TYPE_COMBO,
    IDC_FREQ_COMBO,
    IDC_PRIORITY_COMBO,
    IDC_PROGRESS_DATE_EDIT,
    IDC_PROGRESS_PCT_EDIT,
    IDC_ADD_BTN,
    IDC_REMOVE_BTN,
    IDC_MARK_DONE_BTN,
    IDC_EXEC_NEXT_BTN,
    IDC_EXEC_ALL_BTN,
    IDC_UPDATE_PROGRESS_BTN,
    IDC_SAVE_BTN,
    IDC_REFRESH_BTN
};

Scheduler* g_scheduler = nullptr;
HWND g_taskList = nullptr;
HWND g_titleEdit = nullptr;
HWND g_descEdit = nullptr;
HWND g_deadlineEdit = nullptr;
HWND g_execTimeEdit = nullptr;
HWND g_typeCombo = nullptr;
HWND g_freqCombo = nullptr;
HWND g_priorityCombo = nullptr;
HWND g_progressDateEdit = nullptr;
HWND g_progressPctEdit = nullptr;
HWND g_freqLabel = nullptr;
HWND g_execLabel = nullptr;
std::vector<int> g_visibleTaskIds;

std::wstring utf8ToWide(const std::string& text) {
    if (text.empty()) {
        return L"";
    }
    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    if (size <= 0) {
        return L"";
    }
    std::wstring result(size - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &result[0], size);
    return result;
}

std::string wideToUtf8(const std::wstring& text) {
    if (text.empty()) {
        return "";
    }
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0) {
        return "";
    }
    std::string result(size - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, &result[0], size, nullptr, nullptr);
    return result;
}

std::string getText(HWND control) {
    int length = GetWindowTextLengthW(control);
    if (length <= 0) {
        return "";
    }
    std::wstring text(length, L'\0');
    GetWindowTextW(control, &text[0], length + 1);
    return wideToUtf8(text);
}

void showInfo(HWND hwnd, const std::wstring& message, const std::wstring& title = L"Task Scheduler GUI") {
    MessageBoxW(hwnd, message.c_str(), title.c_str(), MB_OK | MB_ICONINFORMATION);
}

void showError(HWND hwnd, const std::wstring& message) {
    MessageBoxW(hwnd, message.c_str(), L"Task Scheduler GUI", MB_OK | MB_ICONERROR);
}

int selectedTaskId() {
    int selectedIndex = static_cast<int>(SendMessageW(g_taskList, LB_GETCURSEL, 0, 0));
    if (selectedIndex == LB_ERR || selectedIndex < 0 ||
        selectedIndex >= static_cast<int>(g_visibleTaskIds.size())) {
        return -1;
    }
    return g_visibleTaskIds[selectedIndex];
}

void updateTypeSpecificInputs() {
    int typeIdx = static_cast<int>(SendMessageW(g_typeCombo, CB_GETCURSEL, 0, 0));
    bool recurringSelected = (typeIdx == 1);
    EnableWindow(g_freqCombo, recurringSelected ? TRUE : FALSE);
    EnableWindow(g_freqLabel, recurringSelected ? TRUE : FALSE);
    EnableWindow(g_execTimeEdit, recurringSelected ? FALSE : TRUE);
    EnableWindow(g_execLabel, recurringSelected ? FALSE : TRUE);
}

void refreshTaskList() {
    SendMessageW(g_taskList, LB_RESETCONTENT, 0, 0);
    g_visibleTaskIds.clear();

    const auto& tasks = g_scheduler->getAllTasks();
    for (const auto& task : tasks) {
        std::ostringstream line;
        line << "ID " << task->getId()
             << " | " << task->getTitle()
             << " | Type: " << task->getType()
             << " | Priority: " << task->getPriority()
             << " | " << (task->isCompleted() ? "Completed" : "Pending");

        std::wstring wideLine = utf8ToWide(line.str());
        SendMessageW(g_taskList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(wideLine.c_str()));
        g_visibleTaskIds.push_back(task->getId());
    }
}

RecurringTask::Frequency comboToFrequency() {
    int selected = static_cast<int>(SendMessageW(g_freqCombo, CB_GETCURSEL, 0, 0));
    if (selected == 1) return RecurringTask::Frequency::WEEKLY;
    if (selected == 2) return RecurringTask::Frequency::MONTHLY;
    return RecurringTask::Frequency::DAILY;
}

int comboToPriority() {
    int selected = static_cast<int>(SendMessageW(g_priorityCombo, CB_GETCURSEL, 0, 0));
    if (selected < 0) {
        return 3;
    }
    return selected + 1;
}

void onAddTask(HWND hwnd) {
    std::string title = getText(g_titleEdit);
    std::string desc = getText(g_descEdit);
    std::string deadline = getText(g_deadlineEdit);
    std::string executionTime = getText(g_execTimeEdit);

    if (title.empty()) {
        showError(hwnd, L"Title is required.");
        return;
    }

    int priority = comboToPriority();
    int typeIdx = static_cast<int>(SendMessageW(g_typeCombo, CB_GETCURSEL, 0, 0));
    int id = g_scheduler->generateId();

    if (typeIdx == 1) {
        auto recurringTask = std::make_shared<RecurringTask>(
            id, title, desc, priority, deadline, comboToFrequency());
        g_scheduler->addTask(recurringTask);
    } else {
        if (executionTime.empty()) {
            executionTime = "09:00 AM";
        }
        auto oneTimeTask = std::make_shared<OneTimeTask>(
            id, title, desc, priority, deadline, executionTime);
        g_scheduler->addTask(oneTimeTask);
    }

    g_scheduler->saveToFile();
    refreshTaskList();

    SetWindowTextW(g_titleEdit, L"");
    SetWindowTextW(g_descEdit, L"");
    SetWindowTextW(g_deadlineEdit, L"");
    SetWindowTextW(g_execTimeEdit, L"");
    showInfo(hwnd, L"Task added successfully.");
}

void onRemoveTask(HWND hwnd) {
    int id = selectedTaskId();
    if (id < 0) {
        showError(hwnd, L"Select a task from the list first.");
        return;
    }
    g_scheduler->removeTask(id);
    g_scheduler->saveToFile();
    refreshTaskList();
    showInfo(hwnd, L"Task removed.");
}

void onMarkDone(HWND hwnd) {
    int id = selectedTaskId();
    if (id < 0) {
        showError(hwnd, L"Select a task from the list first.");
        return;
    }
    g_scheduler->markTaskDone(id);
    g_scheduler->saveToFile();
    refreshTaskList();
    showInfo(hwnd, L"Task marked as completed.");
}

void onExecuteNext(HWND hwnd) {
    g_scheduler->executeNext();
    g_scheduler->saveToFile();
    refreshTaskList();
    showInfo(hwnd, L"Executed next task by priority.");
}

void onExecuteAll(HWND hwnd) {
    g_scheduler->executeAll();
    g_scheduler->saveToFile();
    refreshTaskList();
    showInfo(hwnd, L"Executed all pending tasks.");
}

void onUpdateProgress(HWND hwnd) {
    int id = selectedTaskId();
    if (id < 0) {
        showError(hwnd, L"Select a task from the list first.");
        return;
    }

    std::string date = getText(g_progressDateEdit);
    std::string pctText = getText(g_progressPctEdit);

    if (date.empty() || pctText.empty()) {
        showError(hwnd, L"Enter both date (YYYY-MM-DD) and percentage.");
        return;
    }

    int pct = 0;
    try {
        pct = std::stoi(pctText);
    } catch (...) {
        showError(hwnd, L"Percentage must be a number between 0 and 100.");
        return;
    }

    g_scheduler->updateTaskDailyProgress(id, date, pct);
    auto task = g_scheduler->findTaskById(id);
    if (!task) {
        showError(hwnd, L"Task not found.");
        return;
    }

    int stored = task->getDailyProgress(date);
    if (stored < 0) {
        showError(hwnd, L"Invalid date format. Use YYYY-MM-DD.");
        return;
    }

    g_scheduler->saveToFile();
    refreshTaskList();

    std::wstringstream msg;
    msg << L"Daily progress saved: " << stored << L"%";
    showInfo(hwnd, msg.str());
}

void onSave(HWND hwnd) {
    g_scheduler->saveToFile();
    showInfo(hwnd, L"All tasks saved to data/tasks.txt.");
}

void createControls(HWND hwnd) {
    CreateWindowW(L"STATIC", L"Tasks",
                  WS_VISIBLE | WS_CHILD,
                  20, 20, 100, 22, hwnd, nullptr, nullptr, nullptr);

    g_taskList = CreateWindowW(
        L"LISTBOX", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY,
        20, 45, 560, 560,
        hwnd, reinterpret_cast<HMENU>(IDC_TASK_LIST), nullptr, nullptr);

    int x = 610;
    int w = 380;

    CreateWindowW(L"STATIC", L"Task Type",
                  WS_VISIBLE | WS_CHILD,
                  x, 20, 100, 22, hwnd, nullptr, nullptr, nullptr);
    g_typeCombo = CreateWindowW(
        L"COMBOBOX", nullptr,
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_BORDER,
        x, 45, w, 220, hwnd, reinterpret_cast<HMENU>(IDC_TYPE_COMBO), nullptr, nullptr);
    SendMessageW(g_typeCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"One-Time"));
    SendMessageW(g_typeCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Recurring"));
    SendMessageW(g_typeCombo, CB_SETCURSEL, 0, 0);

    CreateWindowW(L"STATIC", L"Title",
                  WS_VISIBLE | WS_CHILD,
                  x, 80, 100, 22, hwnd, nullptr, nullptr, nullptr);
    g_titleEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x, 102, w, 24, hwnd, reinterpret_cast<HMENU>(IDC_TITLE_EDIT), nullptr, nullptr);

    CreateWindowW(L"STATIC", L"Description",
                  WS_VISIBLE | WS_CHILD,
                  x, 134, 100, 22, hwnd, nullptr, nullptr, nullptr);
    g_descEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOVSCROLL | ES_MULTILINE,
        x, 156, w, 60, hwnd, reinterpret_cast<HMENU>(IDC_DESC_EDIT), nullptr, nullptr);

    CreateWindowW(L"STATIC", L"Priority (1-5)",
                  WS_VISIBLE | WS_CHILD,
                  x, 224, 100, 22, hwnd, nullptr, nullptr, nullptr);
    g_priorityCombo = CreateWindowW(
        L"COMBOBOX", nullptr,
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_BORDER,
        x, 246, 120, 220, hwnd, reinterpret_cast<HMENU>(IDC_PRIORITY_COMBO), nullptr, nullptr);
    SendMessageW(g_priorityCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"1"));
    SendMessageW(g_priorityCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"2"));
    SendMessageW(g_priorityCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"3"));
    SendMessageW(g_priorityCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"4"));
    SendMessageW(g_priorityCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"5"));
    SendMessageW(g_priorityCombo, CB_SETCURSEL, 2, 0);

    CreateWindowW(L"STATIC", L"Deadline (YYYY-MM-DD)",
                  WS_VISIBLE | WS_CHILD,
                  x + 140, 224, 180, 22, hwnd, nullptr, nullptr, nullptr);
    g_deadlineEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x + 140, 246, 240, 24, hwnd, reinterpret_cast<HMENU>(IDC_DEADLINE_EDIT), nullptr, nullptr);

    g_execLabel = CreateWindowW(L"STATIC", L"Execution Time",
                                WS_VISIBLE | WS_CHILD,
                                x, 280, 120, 22, hwnd, nullptr, nullptr, nullptr);
    g_execTimeEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x, 302, 170, 24, hwnd, reinterpret_cast<HMENU>(IDC_EXEC_TIME_EDIT), nullptr, nullptr);
    SetWindowTextW(g_execTimeEdit, L"09:00 AM");

    g_freqLabel = CreateWindowW(L"STATIC", L"Frequency",
                                WS_VISIBLE | WS_CHILD,
                                x + 190, 280, 100, 22, hwnd, nullptr, nullptr, nullptr);
    g_freqCombo = CreateWindowW(
        L"COMBOBOX", nullptr,
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_BORDER,
        x + 190, 302, 190, 220, hwnd, reinterpret_cast<HMENU>(IDC_FREQ_COMBO), nullptr, nullptr);
    SendMessageW(g_freqCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Daily"));
    SendMessageW(g_freqCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Weekly"));
    SendMessageW(g_freqCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Monthly"));
    SendMessageW(g_freqCombo, CB_SETCURSEL, 0, 0);

    CreateWindowW(L"STATIC", L"Daily Progress Date",
                  WS_VISIBLE | WS_CHILD,
                  x, 340, 140, 22, hwnd, nullptr, nullptr, nullptr);
    g_progressDateEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x, 362, 170, 24, hwnd, reinterpret_cast<HMENU>(IDC_PROGRESS_DATE_EDIT), nullptr, nullptr);
    SetWindowTextW(g_progressDateEdit, L"2026-04-23");

    CreateWindowW(L"STATIC", L"Completion %",
                  WS_VISIBLE | WS_CHILD,
                  x + 190, 340, 110, 22, hwnd, nullptr, nullptr, nullptr);
    g_progressPctEdit = CreateWindowW(
        L"EDIT", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x + 190, 362, 70, 24, hwnd, reinterpret_cast<HMENU>(IDC_PROGRESS_PCT_EDIT), nullptr, nullptr);
    SetWindowTextW(g_progressPctEdit, L"50");

    CreateWindowW(L"BUTTON", L"Add Task",
                  WS_VISIBLE | WS_CHILD,
                  x, 410, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_ADD_BTN), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Remove Selected",
                  WS_VISIBLE | WS_CHILD,
                  x + 130, 410, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_REMOVE_BTN), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Mark Done",
                  WS_VISIBLE | WS_CHILD,
                  x + 260, 410, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_MARK_DONE_BTN), nullptr, nullptr);

    CreateWindowW(L"BUTTON", L"Execute Next",
                  WS_VISIBLE | WS_CHILD,
                  x, 452, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_EXEC_NEXT_BTN), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Execute All",
                  WS_VISIBLE | WS_CHILD,
                  x + 130, 452, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_EXEC_ALL_BTN), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Update Daily %",
                  WS_VISIBLE | WS_CHILD,
                  x + 260, 452, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_UPDATE_PROGRESS_BTN), nullptr, nullptr);

    CreateWindowW(L"BUTTON", L"Save",
                  WS_VISIBLE | WS_CHILD,
                  x, 494, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_SAVE_BTN), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Refresh List",
                  WS_VISIBLE | WS_CHILD,
                  x + 130, 494, 120, 32, hwnd, reinterpret_cast<HMENU>(IDC_REFRESH_BTN), nullptr, nullptr);

    updateTypeSpecificInputs();
}

LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            createControls(hwnd);
            refreshTaskList();
            return 0;

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_TYPE_COMBO && HIWORD(wParam) == CBN_SELCHANGE) {
                updateTypeSpecificInputs();
                return 0;
            }

            switch (id) {
                case IDC_ADD_BTN:
                    onAddTask(hwnd);
                    return 0;
                case IDC_REMOVE_BTN:
                    onRemoveTask(hwnd);
                    return 0;
                case IDC_MARK_DONE_BTN:
                    onMarkDone(hwnd);
                    return 0;
                case IDC_EXEC_NEXT_BTN:
                    onExecuteNext(hwnd);
                    return 0;
                case IDC_EXEC_ALL_BTN:
                    onExecuteAll(hwnd);
                    return 0;
                case IDC_UPDATE_PROGRESS_BTN:
                    onUpdateProgress(hwnd);
                    return 0;
                case IDC_SAVE_BTN:
                    onSave(hwnd);
                    return 0;
                case IDC_REFRESH_BTN:
                    refreshTaskList();
                    return 0;
            }
            break;
        }

        case WM_DESTROY:
            if (g_scheduler) {
                g_scheduler->saveToFile();
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    g_scheduler = Scheduler::getInstance();

    const wchar_t CLASS_NAME[] = L"TaskSchedulerGuiWindow";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    if (!RegisterClassW(&wc)) {
        MessageBoxW(nullptr, L"Failed to register window class.", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Task Scheduler - C++ GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1030, 700,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) {
        MessageBoxW(nullptr, L"Failed to create window.", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    delete g_scheduler;
    g_scheduler = nullptr;
    return static_cast<int>(msg.wParam);
}
