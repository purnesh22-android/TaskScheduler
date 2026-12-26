#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include "TaskManager.h"

// small ANSI color helpers (works on most terminals)
const std::string KNRM = "\033[0m";
const std::string KRED = "\033[31m";
const std::string KGRN = "\033[32m";
const std::string KYEL = "\033[33m";
const std::string KBLU = "\033[34m";

void showMenu() {
    std::cout << KBLU << "\n--- Task Scheduler ---\n" << KNRM;
    std::cout << "1. Add Task\n";
    std::cout << "2. View Tasks\n";
    std::cout << "3. View Tasks (Sorted by Due Date)\n";
    std::cout << "4. Mark Task Completed\n";
    std::cout << "5. Delete Task\n";
    std::cout << "6. Save and Exit\n";
    std::cout << "Enter choice: ";
}

// Reads one whole line as a number. Returns -1 if it isn't one.
int readNumber() {
    std::string line;
    if (!std::getline(std::cin, line)) return -1;
    try {
        size_t used = 0;
        int n = std::stoi(line, &used);
        return used == line.size() ? n : -1;
    } catch (const std::exception&) {
        return -1;
    }
}

// Accepts an empty string or a real calendar date written as YYYY-MM-DD.
bool validDate(const std::string& d) {
    if (d.empty()) return true;
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i : {0, 1, 2, 3, 5, 6, 8, 9})
        if (!std::isdigit(static_cast<unsigned char>(d[i]))) return false;
    int y = std::stoi(d.substr(0, 4)), mo = std::stoi(d.substr(5, 2)), day = std::stoi(d.substr(8, 2));
    if (mo < 1 || mo > 12 || day < 1) return false;
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return day <= days[mo - 1] + (mo == 2 && leap ? 1 : 0);
}

int main() {
    TaskManager manager;
    const std::string dataFile = "tasks.txt";
    manager.loadFromFile(dataFile);

    int choice = 0;
    do {
        showMenu();
        choice = readNumber();
        if (std::cin.eof()) choice = 6; // input closed: save and leave

        if (choice == 1) {
            std::string title, date;
            std::cout << "Enter task title: ";
            std::getline(std::cin, title);
            std::cout << "Enter due date (YYYY-MM-DD) or leave blank: ";
            std::getline(std::cin, date);
            if (title.empty()) {
                std::cout << KRED << "Title can't be empty.\n" << KNRM;
            } else if (!validDate(date)) {
                std::cout << KRED << "Invalid date. Use YYYY-MM-DD.\n" << KNRM;
            } else {
                manager.addTask(Task(title, date));
                std::cout << KGRN << "Task added successfully.\n" << KNRM;
            }
        }
        else if (choice == 2) {
            manager.listTasks(false);
        }
        else if (choice == 3) {
            manager.listTasks(true); // sorted by date (lexicographic YYYY-MM-DD)
        }
        else if (choice == 4) {
            std::cout << "Enter task number to mark completed: ";
            int num = readNumber();
            manager.markCompleted(num);
        }
        else if (choice == 5) {
            std::cout << "Enter task number to delete: ";
            int num = readNumber();
            manager.deleteTask(num);
        }
        else if (choice == 6) {
            manager.saveToFile(dataFile);
            std::cout << KGRN << "Tasks saved. Exiting...\n" << KNRM;
        }
        else {
            std::cout << KRED << "Invalid choice. Try again.\n" << KNRM;
        }

    } while (choice != 6);

    return 0;
}
