# Student Management System (C++ & Qt Widgets)

A simple desktop GUI app to manage students (Add / Delete / Search).

## Build (CMake + Qt 6)

```bash
# 1) Configure
cmake -S . -B build

# 2) Build
cmake --build build --config Release

# 3) Run
./build/StudentManagementSystem
```

> Make sure Qt 6 (Widgets) and a C++17 compiler are installed. On Windows, use the Qt kit with MinGW or MSVC.

## UI
- `txtName`, `txtRoll`, `txtDepartment`
- `btnAdd`, `btnDelete`, `btnSearch`
- `tableWidget` shows all students
