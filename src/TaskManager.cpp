\
        #include "TaskManager.h"
        #include <iostream>
        #include <fstream>
        #include <algorithm>

        void TaskManager::addTask(const Task& t) {
            tasks.push_back(t);
        }

        void TaskManager::listTasks(bool sortedByDate) const {
            if (tasks.empty()) {
                std::cout << "No tasks available.\n";
                return;
            }

            // create an index list to optionally sort by dueDate (string lexicographic is OK for YYYY-MM-DD)
            std::vector<int> idx(tasks.size());
            for (size_t i = 0; i < idx.size(); ++i) idx[i] = (int)i;

            if (sortedByDate) {
                std::sort(idx.begin(), idx.end(), [this](int a, int b) {
                    const std::string &da = tasks[a].getDueDate();
                    const std::string &db = tasks[b].getDueDate();
                    if (da == db) return a < b; // stable-ish
                    // empty dates go last
                    if (da.empty()) return false;
                    if (db.empty()) return true;
                    return da < db;
                });
            }

            for (size_t i = 0; i < idx.size(); ++i) {
                int displayNumber = (int)i + 1;
                const Task &t = tasks[idx[i]];
                std::cout << displayNumber << ". " << t.toString() << "\n";
            }
        }

        void TaskManager::markCompleted(int index) {
            if (index > 0 && index <= (int)tasks.size()) {
                tasks[index - 1].markCompleted();
                std::cout << "Task marked as completed!\n";
            } else {
                std::cout << "Invalid task number.\n";
            }
        }

        void TaskManager::deleteTask(int index) {
            if (index > 0 && index <= (int)tasks.size()) {
                tasks.erase(tasks.begin() + index - 1);
                std::cout << "Task deleted.\n";
            } else {
                std::cout << "Invalid task number.\n";
            }
        }

        void TaskManager::saveToFile(const std::string& filename) const {
            std::ofstream file(filename);
            for (const auto& task : tasks) {
                file << task.serialize() << "\n";
            }
            file.close();
        }

        void TaskManager::loadFromFile(const std::string& filename) {
            tasks.clear();
            std::ifstream file(filename);
            if (!file.is_open()) return;
            std::string line;
            while (getline(file, line)) {
                if (!line.empty())
                    tasks.push_back(Task::deserialize(line));
            }
            file.close();
        }
