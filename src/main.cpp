\
        #include <iostream>
        #include <string>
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

        int main() {
            TaskManager manager;
            const std::string dataFile = "tasks.txt";
            manager.loadFromFile(dataFile);

            int choice = 0;
            do {
                showMenu();
                if (!(std::cin >> choice)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\\n');
                    std::cout << KRED << "Invalid input. Please enter a number.\n" << KNRM;
                    continue;
                }
                std::cin.ignore();

                if (choice == 1) {
                    std::string title, date;
                    std::cout << "Enter task title: ";
                    std::getline(std::cin, title);
                    std::cout << "Enter due date (YYYY-MM-DD) or leave blank: ";
                    std::getline(std::cin, date);
                    manager.addTask(Task(title, date));
                    std::cout << KGRN << "Task added successfully.\n" << KNRM;
                }
                else if (choice == 2) {
                    manager.listTasks(false);
                }
                else if (choice == 3) {
                    manager.listTasks(true); // sorted by date (lexicographic YYYY-MM-DD)
                }
                else if (choice == 4) {
                    int num;
                    std::cout << "Enter task number to mark completed: ";
                    std::cin >> num;
                    std::cin.ignore();
                    manager.markCompleted(num);
                }
                else if (choice == 5) {
                    int num;
                    std::cout << "Enter task number to delete: ";
                    std::cin >> num;
                    std::cin.ignore();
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
