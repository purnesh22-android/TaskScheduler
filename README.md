# 🗓️ TaskScheduler (C++)

[![Build](https://github.com/Unmatched-codevibe/TaskScheduler/actions/workflows/build.yml/badge.svg)](https://github.com/Unmatched-codevibe/TaskScheduler/actions/workflows/build.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![License: MIT](https://img.shields.io/badge/License-MIT-green)

A simple command-line task scheduler written in C++.

## Features
- Add tasks with a title and optional due date (YYYY-MM-DD).
- View tasks in insertion order.
- View tasks sorted by due date, with the same task numbers as the main list.
- Mark tasks as completed.
- Delete tasks.
- Persistent storage to `tasks.txt`.
- Small CLI polish: ANSI color output (no external libraries).

## Example

```text
Enter choice: 3
2. Submit report | Due: 2027-01-05 | [Pending]
1. Buy milk; eggs | Due: 2027-01-10 | [Done]
```

## Build & Run
```bash
g++ -std=c++17 src/*.cpp -o TaskScheduler
./TaskScheduler
```

## Project Structure
```
TaskScheduler/
├── src/
│   ├── main.cpp
│   ├── Task.h
│   ├── TaskManager.h
│   └── TaskManager.cpp
├── tests/
├── README.md
└── .gitignore
```

## Notes
- Due date sorting uses simple string comparison; it expects `YYYY-MM-DD` format for correct ordering.
- This project intentionally avoids external dependencies so it's easy to compile and demonstrate intermediate C++ skills.

## Future Improvements
- Add unit tests.
- Add a small TUI library (e.g., ncurses) for a nicer interface.
