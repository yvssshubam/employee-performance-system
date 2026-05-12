# Employee Performance System

A console-based C++ application for managing employees and tracking their performance bonuses across three distinct roles. Built using object-oriented principles including abstraction, inheritance, polymorphism, and smart pointers for memory safety.

## Features

- Add employees across three role types: Production Worker, Quality Inspector, and Manager
- Role-specific bonus calculation logic via polymorphic methods
- View all employees with their details and computed bonuses
- Delete employees by ID
- Persist employee data to a plain text file (`employees.txt`)
- Export a performance report in CSV format (`performance_report.csv`)

## Role Definitions

| Role | Performance Metric | Bonus Formula |
|------|--------------------|---------------|
| Production Worker | Units Produced | `units * 10` |
| Quality Inspector | Defects Reduced | `defects * 20` |
| Manager | Team Performance Score | `score * 50` |

## Project Structure

```
.
├── emp.cpp                  # Main source file
├── employees.txt            # Generated after saving data
└── performance_report.csv   # Generated after exporting report
```

## Design Overview

The system follows a clean class hierarchy:

- **`Employee`** is an abstract base class holding common fields (id, name, department, salary) and declaring pure virtual methods: `calculateBonus()`, `displayDetails()`, `saveToFile()`, and `exportCSV()`.
- **`ProductionWorker`**, **`QualityInspector`**, and **`Manager`** are concrete subclasses that override the base methods with role-specific behavior.
- **`EmployeeSystem`** is the controller class managing a `vector<shared_ptr<Employee>>` and exposing CRUD operations plus file I/O.

Smart pointers (`std::shared_ptr`) handle automatic memory cleanup, eliminating the need for manual `delete` calls.

## Build & Run

### Prerequisites
- A C++ compiler supporting C++11 or later (g++, clang++, MSVC)

### Compile
```bash
g++ -std=c++11 emp.cpp -o emp
```

### Run
```bash
./emp
```

On Windows:
```bash
emp.exe
```

## Usage

After launching, you'll see a menu:

```
========== EMPLOYEE PERFORMANCE SYSTEM ==========
1. Add Production Worker
2. Add Quality Inspector
3. Add Manager
4. View Employees
5. Delete Employee
6. Save Data to File
7. Export CSV Report
8. Exit
```

Enter the corresponding number and follow the prompts.

### Example Session

```
Enter Choice: 1
Enter Employee ID: 101
Enter Name: Ramesh
Enter Department: Assembly
Enter Salary: 45000
Enter Units Produced: 250

Employee Added Successfully!
```

## Output Files

**`employees.txt`** stores employee records in a space-separated format for reloading or auditing.

**`performance_report.csv`** is a clean CSV with columns:
```
ID,Name,Role,Department,Salary,Bonus
```
Open it directly in Excel, Google Sheets, or any data tool.

## Concepts Demonstrated

- Abstract classes and pure virtual functions
- Inheritance and runtime polymorphism
- Smart pointers (`std::shared_ptr`, `std::make_shared`)
- STL containers (`std::vector`)
- File I/O with `ifstream` / `ofstream`
- Menu-driven program design

## Possible Extensions

- Load employees back from `employees.txt` on startup
- Update existing employee records
- Search and filter by department or role
- Input validation for IDs, salaries, and numeric fields
- Support employee names with spaces (currently `cin >> name` reads one word)

## License

Free to use for learning and personal projects.
