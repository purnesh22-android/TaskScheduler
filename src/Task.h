\
        #ifndef TASK_H
        #define TASK_H

        #include <string>

        class Task {
        private:
            std::string title;
            std::string dueDate; // stored as YYYY-MM-DD (string-wise sortable)
            bool completed;

        public:
            Task(std::string t = "", std::string d = "", bool c = false)
                : title(t), dueDate(d), completed(c) {}

            std::string getTitle() const { return title; }
            std::string getDueDate() const { return dueDate; }
            bool isCompleted() const { return completed; }

            void markCompleted() { completed = true; }

            std::string toString() const {
                // simple, human readable line (no color here)
                return title + " | Due: " + dueDate + " | " + (completed ? "[Done]" : "[Pending]");
            }

            std::string serialize() const {
                // simple semicolon-separated storage
                return title + ";" + dueDate + ";" + (completed ? "1" : "0");
            }

            static Task deserialize(const std::string& line) {
                size_t pos1 = line.find(';');
                size_t pos2 = line.find(';', pos1 + 1);
                std::string t = (pos1 == std::string::npos) ? "" : line.substr(0, pos1);
                std::string d = (pos1 == std::string::npos || pos2 == std::string::npos) ? "" : line.substr(pos1 + 1, pos2 - pos1 - 1);
                bool c = (pos2 != std::string::npos && line.substr(pos2 + 1) == "1");
                return Task(t, d, c);
            }
        };

        #endif
