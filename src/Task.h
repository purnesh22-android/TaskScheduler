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
        // Read from the right, so a ';' inside the title is kept.
        size_t last = line.rfind(';');
        if (last == std::string::npos || last == 0) return Task(line);
        size_t mid = line.rfind(';', last - 1);
        if (mid == std::string::npos) return Task(line);
        return Task(line.substr(0, mid), line.substr(mid + 1, last - mid - 1),
                    line.substr(last + 1) == "1");
    }
};

#endif
