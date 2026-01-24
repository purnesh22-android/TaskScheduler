\
        # TaskScheduler (C++)

        A simple command-line task scheduler written in C++.

        ## Features
        - Add tasks with a title and optional due date (YYYY-MM-DD).
        - View tasks in insertion order.
        - View tasks sorted by due date (lexicographic sort on YYYY-MM-DD).
        - Mark tasks as completed.
        - Delete tasks.
        - Persistent storage to `tasks.txt`.
        - Small CLI polish: ANSI color output (no external libraries).

        ## Build & Run
        ```bash
        g++ src/*.cpp -o TaskScheduler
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
        ├── tasks.txt
        ├── README.md
        └── .gitignore
        ```

        ## Notes
        - Due date sorting uses simple string comparison; it expects `YYYY-MM-DD` format for correct ordering.
        - This project intentionally avoids external dependencies so it's easy to compile and demonstrate intermediate C++ skills.

        ## Future Improvements
        - Add proper date parsing and validation.
        - Add unit tests.
        - Add a small TUI library (e.g., ncurses) for a nicer interface.
