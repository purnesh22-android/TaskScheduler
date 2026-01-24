\
        #ifndef TASKMANAGER_H
        #define TASKMANAGER_H

        #include <vector>
        #include <string>
        #include "Task.h"

        class TaskManager {
        private:
            std::vector<Task> tasks;

        public:
            void addTask(const Task& t);
            void listTasks(bool sortedByDate = false) const;
            void markCompleted(int index);
            void deleteTask(int index);
            void saveToFile(const std::string& filename) const;
            void loadFromFile(const std::string& filename);
            size_t size() const { return tasks.size(); }
        };

        #endif
