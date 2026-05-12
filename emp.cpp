#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <iomanip>

using namespace std;

// ================= ABSTRACT BASE CLASS =================
class Employee {
protected:
    int employeeId;
    string name;
    string department;
    double salary;

public:
    Employee(int id, string n, string dept, double sal)
        : employeeId(id), name(n), department(dept), salary(sal) {}

    virtual ~Employee() {}

    virtual double calculateBonus() = 0;
    virtual void displayDetails() = 0;
    virtual void saveToFile(ofstream &outFile) = 0;
    virtual void exportCSV(ofstream &csvFile) = 0;

    int getId() {
        return employeeId;
    }
};

// ================= PRODUCTION WORKER =================
class ProductionWorker : public Employee {
private:
    int unitsProduced;

public:
    ProductionWorker(int id, string n, string dept,
                     double sal, int units)
        : Employee(id, n, dept, sal),
          unitsProduced(units) {}

    double calculateBonus() override {
        return unitsProduced * 10;
    }

    void displayDetails() override {
        cout << "\n===== Production Worker =====\n";
        cout << "ID: " << employeeId << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: " << salary << endl;
        cout << "Units Produced: " << unitsProduced << endl;
        cout << "Bonus: " << calculateBonus() << endl;
    }

    void saveToFile(ofstream &outFile) override {
        outFile << "ProductionWorker "
                << employeeId << " "
                << name << " "
                << department << " "
                << salary << " "
                << unitsProduced << endl;
    }

    void exportCSV(ofstream &csvFile) override {
        csvFile << employeeId << ","
                << name << ","
                << "ProductionWorker" << ","
                << department << ","
                << salary << ","
                << calculateBonus() << endl;
    }
};

// ================= QUALITY INSPECTOR =================
class QualityInspector : public Employee {
private:
    int defectsReduced;

public:
    QualityInspector(int id, string n, string dept,
                     double sal, int defects)
        : Employee(id, n, dept, sal),
          defectsReduced(defects) {}

    double calculateBonus() override {
        return defectsReduced * 20;
    }

    void displayDetails() override {
        cout << "\n===== Quality Inspector =====\n";
        cout << "ID: " << employeeId << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: " << salary << endl;
        cout << "Defects Reduced: " << defectsReduced << endl;
        cout << "Bonus: " << calculateBonus() << endl;
    }

    void saveToFile(ofstream &outFile) override {
        outFile << "QualityInspector "
                << employeeId << " "
                << name << " "
                << department << " "
                << salary << " "
                << defectsReduced << endl;
    }

    void exportCSV(ofstream &csvFile) override {
        csvFile << employeeId << ","
                << name << ","
                << "QualityInspector" << ","
                << department << ","
                << salary << ","
                << calculateBonus() << endl;
    }
};

// ================= MANAGER =================
class Manager : public Employee {
private:
    int teamPerformanceScore;

public:
    Manager(int id, string n, string dept,
            double sal, int score)
        : Employee(id, n, dept, sal),
          teamPerformanceScore(score) {}

    double calculateBonus() override {
        return teamPerformanceScore * 50;
    }

    void displayDetails() override {
        cout << "\n===== Manager =====\n";
        cout << "ID: " << employeeId << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: " << salary << endl;
        cout << "Team Performance Score: "
             << teamPerformanceScore << endl;
        cout << "Bonus: " << calculateBonus() << endl;
    }

    void saveToFile(ofstream &outFile) override {
        outFile << "Manager "
                << employeeId << " "
                << name << " "
                << department << " "
                << salary << " "
                << teamPerformanceScore << endl;
    }

    void exportCSV(ofstream &csvFile) override {
        csvFile << employeeId << ","
                << name << ","
                << "Manager" << ","
                << department << ","
                << salary << ","
                << calculateBonus() << endl;
    }
};

// ================= CRUD OPERATIONS =================
class EmployeeSystem {
private:
    vector<shared_ptr<Employee>> employees;

public:
    void addEmployee(shared_ptr<Employee> emp) {
        employees.push_back(emp);
        cout << "\nEmployee Added Successfully!\n";
    }

    void viewEmployees() {
        if (employees.empty()) {
            cout << "\nNo Employees Found!\n";
            return;
        }

        for (auto &emp : employees) {
            emp->displayDetails();
        }
    }

    void deleteEmployee(int id) {
        for (auto it = employees.begin();
             it != employees.end(); ++it) {

            if ((*it)->getId() == id) {
                employees.erase(it);
                cout << "\nEmployee Deleted Successfully!\n";
                return;
            }
        }

        cout << "\nEmployee Not Found!\n";
    }

    void saveData() {
        ofstream outFile("employees.txt");

        for (auto &emp : employees) {
            emp->saveToFile(outFile);
        }

        outFile.close();

        cout << "\nData Saved to File Successfully!\n";
    }

    void exportCSVReport() {
        ofstream csvFile("performance_report.csv");

        csvFile << "ID,Name,Role,Department,Salary,Bonus\n";

        for (auto &emp : employees) {
            emp->exportCSV(csvFile);
        }

        csvFile.close();

        cout << "\nCSV Report Exported Successfully!\n";
    }
};

// ================= MAIN FUNCTION =================
int main() {

    EmployeeSystem system;

    int choice;

    do {
        cout << "\n========== EMPLOYEE PERFORMANCE SYSTEM ==========\n";
        cout << "1. Add Production Worker\n";
        cout << "2. Add Quality Inspector\n";
        cout << "3. Add Manager\n";
        cout << "4. View Employees\n";
        cout << "5. Delete Employee\n";
        cout << "6. Save Data to File\n";
        cout << "7. Export CSV Report\n";
        cout << "8. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 3) {

            int id;
            string name, dept;
            double salary;

            cout << "Enter Employee ID: ";
            cin >> id;

            cout << "Enter Name: ";
            cin >> name;

            cout << "Enter Department: ";
            cin >> dept;

            cout << "Enter Salary: ";
            cin >> salary;

            if (choice == 1) {
                int units;

                cout << "Enter Units Produced: ";
                cin >> units;

                system.addEmployee(
                    make_shared<ProductionWorker>(
                        id, name, dept, salary, units
                    )
                );
            }

            else if (choice == 2) {
                int defects;

                cout << "Enter Defects Reduced: ";
                cin >> defects;

                system.addEmployee(
                    make_shared<QualityInspector>(
                        id, name, dept, salary, defects
                    )
                );
            }

            else if (choice == 3) {
                int score;

                cout << "Enter Team Performance Score: ";
                cin >> score;

                system.addEmployee(
                    make_shared<Manager>(
                        id, name, dept, salary, score
                    )
                );
            }
        }

        else if (choice == 4) {
            system.viewEmployees();
        }

        else if (choice == 5) {
            int id;

            cout << "Enter Employee ID to Delete: ";
            cin >> id;

            system.deleteEmployee(id);
        }

        else if (choice == 6) {
            system.saveData();
        }

        else if (choice == 7) {
            system.exportCSVReport();
        }

        else if (choice == 8) {
            cout << "\nExiting Program...\n";
        }

        else {
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}