#include "../include/GradeManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

// --- Utility ----------------------------------------------------------------
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen()
{
    std::cout << "\n  Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int getIntInput(const std::string &prompt, int min = 0, int max = 9999)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value >= min && value <= max)
        {
            std::cin.ignore();
            return value;
        }
        std::cout << "  [!] Invalid input. Enter a number between " << min << " and " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double getDoubleInput(const std::string &prompt, double min = 0.0, double max = 100.0)
{
    double value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value >= min && value <= max)
        {
            std::cin.ignore();
            return value;
        }
        std::cout << "  [!] Invalid input. Enter a number between " << min << " and " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string getStringInput(const std::string &prompt)
{
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// --- Menus ------------------------------------------------------------------
void printBanner()
{
    std::cout << R"(
  +==============================================================+
  |                                                              |
  |       STUDENT GRADE MANAGEMENT SYSTEM  v1.0                 |
  |       Built with C++17  |  OOP + STL + File I/O             |
  |                                                              |
  +==============================================================+
)";
}

void printMainMenu()
{
    std::cout << "\n  +-----------------------------+\n";
    std::cout << "  |         MAIN MENU            |\n";
    std::cout << "  +-----------------------------+\n";
    std::cout << "  |  1. Student Management       |\n";
    std::cout << "  |  2. Grade Management         |\n";
    std::cout << "  |  3. Search & Filter          |\n";
    std::cout << "  |  4. Reports & Analytics      |\n";
    std::cout << "  |  5. Export to CSV            |\n";
    std::cout << "  |  0. Exit                     |\n";
    std::cout << "  +-----------------------------+\n";
}

// --- Student Management -----------------------------------------------------
void studentMenu(GradeManager &mgr)
{
    while (true)
    {
        clearScreen();
        std::cout << "\n  +== STUDENT MANAGEMENT =======+\n";
        std::cout << "  |  1. Add Student             |\n";
        std::cout << "  |  2. Remove Student          |\n";
        std::cout << "  |  3. Update Student Name     |\n";
        std::cout << "  |  4. View All Students       |\n";
        std::cout << "  |  5. View Student Details    |\n";
        std::cout << "  |  0. Back                    |\n";
        std::cout << "  +=============================+\n";

        int choice = getIntInput("  >> ", 0, 5);

        if (choice == 0)
            break;

        if (choice == 1)
        {
            std::string name = getStringInput("  Enter student name: ");
            std::string roll = getStringInput("  Enter roll number:  ");
            if (mgr.addStudent(name, roll))
                std::cout << "  [+] Student added successfully!\n";
            else
                std::cout << "  [!] Failed to add student.\n";
            pauseScreen();
        }
        else if (choice == 2)
        {
            int id = getIntInput("  Enter student ID to remove: ", 1);
            if (mgr.removeStudent(id))
                std::cout << "  [-] Student removed.\n";
            else
                std::cout << "  [!] Student not found.\n";
            pauseScreen();
        }
        else if (choice == 3)
        {
            int id = getIntInput("  Enter student ID: ", 1);
            std::string newName = getStringInput("  Enter new name: ");
            if (mgr.updateStudentName(id, newName))
                std::cout << "  [*] Name updated.\n";
            else
                std::cout << "  [!] Update failed.\n";
            pauseScreen();
        }
        else if (choice == 4)
        {
            mgr.displayAllStudents();
            pauseScreen();
        }
        else if (choice == 5)
        {
            int id = getIntInput("  Enter student ID: ", 1);
            Student *s = mgr.getStudent(id);
            if (s)
                s->displayGrades();
            else
                std::cout << "  [!] Student not found.\n";
            pauseScreen();
        }
    }
}

// --- Grade Management -------------------------------------------------------
void gradeMenu(GradeManager &mgr)
{
    while (true)
    {
        clearScreen();
        std::cout << "\n  +== GRADE MANAGEMENT =========+\n";
        std::cout << "  |  1. Add/Update Grade        |\n";
        std::cout << "  |  2. Remove Grade            |\n";
        std::cout << "  |  3. View Student Grades     |\n";
        std::cout << "  |  0. Back                    |\n";
        std::cout << "  +=============================+\n";

        int choice = getIntInput("  >> ", 0, 3);
        if (choice == 0)
            break;

        if (choice == 1)
        {
            int id = getIntInput("  Enter student ID: ", 1);
            std::string subject = getStringInput("  Enter subject name: ");
            double grade = getDoubleInput("  Enter grade (0-100): ", 0, 100);
            if (mgr.addGrade(id, subject, grade))
                std::cout << "  [+] Grade recorded.\n";
            else
                std::cout << "  [!] Failed. Check student ID and grade value.\n";
            pauseScreen();
        }
        else if (choice == 2)
        {
            int id = getIntInput("  Enter student ID: ", 1);
            std::string subject = getStringInput("  Enter subject name: ");
            if (mgr.removeGrade(id, subject))
                std::cout << "  [-] Grade removed.\n";
            else
                std::cout << "  [!] Grade not found.\n";
            pauseScreen();
        }
        else if (choice == 3)
        {
            int id = getIntInput("  Enter student ID: ", 1);
            Student *s = mgr.getStudent(id);
            if (s)
                s->displayGrades();
            else
                std::cout << "  [!] Student not found.\n";
            pauseScreen();
        }
    }
}

// --- Search & Filter --------------------------------------------------------
void searchMenu(GradeManager &mgr)
{
    while (true)
    {
        clearScreen();
        std::cout << "\n  +== SEARCH & FILTER ==========+\n";
        std::cout << "  |  1. Search by Name          |\n";
        std::cout << "  |  2. Search by Roll No.      |\n";
        std::cout << "  |  3. Top N Students          |\n";
        std::cout << "  |  4. Students Above Grade    |\n";
        std::cout << "  |  5. Failing Students        |\n";
        std::cout << "  |  0. Back                    |\n";
        std::cout << "  +=============================+\n";

        int choice = getIntInput("  >> ", 0, 5);
        if (choice == 0)
            break;

        if (choice == 1)
        {
            std::string q = getStringInput("  Enter name to search: ");
            auto results = mgr.searchByName(q);
            std::cout << "\n  Found " << results.size() << " result(s):\n";
            std::cout << "  " << std::string(70, '-') << "\n";
            std::cout << "  " << std::left << std::setw(5) << "ID" << std::setw(25) << "Name"
                      << std::setw(15) << "Roll No." << std::setw(10) << "Average" << "Grade\n";
            std::cout << "  " << std::string(70, '-') << "\n";
            for (auto &s : results)
            {
                std::cout << "  ";
                s.display();
            }
        }
        else if (choice == 2)
        {
            std::string roll = getStringInput("  Enter roll number: ");
            Student *s = mgr.getStudentByRoll(roll);
            if (s)
                s->displayGrades();
            else
                std::cout << "  [!] Student not found.\n";
        }
        else if (choice == 3)
        {
            int n = getIntInput("  How many top students? ", 1, 50);
            auto top = mgr.getTopStudents(n);
            std::cout << "\n  TOP " << n << " STUDENTS:\n";
            std::cout << "  " << std::string(55, '-') << "\n";
            int rank = 1;
            for (auto &s : top)
            {
                std::cout << "  #" << rank++ << " " << s.getName()
                          << " (" << std::fixed << std::setprecision(2) << s.calculateAverage()
                          << " - " << s.getOverallGrade() << ")\n";
            }
        }
        else if (choice == 4)
        {
            std::string subject = getStringInput("  Enter subject: ");
            double minGrade = getDoubleInput("  Minimum grade: ", 0, 100);
            auto results = mgr.getStudentsByGrade(subject, minGrade);
            std::cout << "\n  Students scoring >= " << minGrade << " in " << subject << ": " << results.size() << "\n";
            for (auto &s : results)
            {
                std::cout << "  - " << s.getName() << " (" << s.getGrade(subject) << ")\n";
            }
        }
        else if (choice == 5)
        {
            auto failing = mgr.getFailingStudents();
            std::cout << "\n  FAILING STUDENTS (avg < 40):\n";
            if (failing.empty())
            {
                std::cout << "  No failing students! Great class performance.\n";
            }
            else
            {
                for (auto &s : failing)
                {
                    std::cout << "  - " << s.getName() << " | Roll: " << s.getRollNumber()
                              << " | Avg: " << std::fixed << std::setprecision(1) << s.calculateAverage() << "\n";
                }
            }
        }
        pauseScreen();
    }
}

// --- Reports ----------------------------------------------------------------
void reportsMenu(GradeManager &mgr)
{
    while (true)
    {
        clearScreen();
        std::cout << "\n  +== REPORTS & ANALYTICS ======+\n";
        std::cout << "  |  1. Class Summary Report    |\n";
        std::cout << "  |  2. Student Rankings        |\n";
        std::cout << "  |  3. Subject Analysis        |\n";
        std::cout << "  |  0. Back                    |\n";
        std::cout << "  +=============================+\n";

        int choice = getIntInput("  >> ", 0, 3);
        if (choice == 0)
            break;

        if (choice == 1)
        {
            mgr.displayClassReport();
        }
        else if (choice == 2)
        {
            mgr.displayRankings();
        }
        else if (choice == 3)
        {
            std::string subject = getStringInput("  Enter subject name: ");
            double avg = mgr.getSubjectAverage(subject);
            Student topper = mgr.getTopperOf(subject);
            std::cout << "\n  === " << subject << " ANALYSIS ===\n";
            std::cout << "  Class Average : " << std::fixed << std::setprecision(2) << avg << "\n";
            if (topper.getId() != 0)
            {
                std::cout << "  Topper        : " << topper.getName()
                          << " (" << topper.getGrade(subject) << ")\n";
            }
        }
        pauseScreen();
    }
}

void loadDemoData(GradeManager &mgr)
{
    if (mgr.getStudentCount() > 0)
        return; // Only load if empty

    std::cout << "\n  Loading demo data...\n";
    mgr.addStudent("Anurag Patel", "CS01");
    mgr.addStudent("Aman", "CS02");
    mgr.addStudent("Prince", "CS03");
    mgr.addStudent("Vivek", "CS04");
    mgr.addStudent("Deepak", "CS05");

    struct GradeData
    {
        int id;
        std::string sub;
        double grade;
    };
    std::vector<GradeData> data = {
        {1, "C++ Programming", 98},
        {1, "Data Structures", 92},
        {1, "Maths", 78},
        {1, "DBMS", 85},
        {1, "OS", 90},
        {2, "C++ Programming", 85},
        {2, "Data Structures", 97},
        {2, "Maths", 91},
        {2, "DBMS", 93},
        {2, "OS", 88},
        {3, "C++ Programming", 72},
        {3, "Data Structures", 68},
        {3, "Maths", 55},
        {3, "DBMS", 70},
        {3, "OS", 65},
        {4, "C++ Programming", 80},
        {4, "Data Structures", 75},
        {4, "Maths", 82},
        {4, "DBMS", 78},
        {4, "OS", 79},
        {5, "C++ Programming", 35},
        {5, "Data Structures", 42},
        {5, "Maths", 38},
        {5, "DBMS", 45},
        {5, "OS", 40},
    };

    for (auto &d : data)
        mgr.addGrade(d.id, d.sub, d.grade);
    std::cout << "  Demo data loaded: 5 students with grades.\n";
}

int main()
{
    GradeManager mgr("data/students.dat");

    clearScreen();
    printBanner();
    std::cout << "\n  Welcome! " << mgr.getStudentCount() << " student(s) loaded from file.\n";

    if (mgr.getStudentCount() == 0)
    {
        std::cout << "\n  No data found. Load demo data? (y/n): ";
        char c;
        std::cin >> c;
        std::cin.ignore();
        if (c == 'y' || c == 'Y')
            loadDemoData(mgr);
    }

    while (true)
    {
        clearScreen();
        printBanner();
        printMainMenu();
        std::cout << "\n  Total Students: " << mgr.getStudentCount()
                  << "  |  Class Average: " << std::fixed << std::setprecision(2) << mgr.getClassAverage() << "\n";

        int choice = getIntInput("\n  Enter choice: ", 0, 5);

        if (choice == 0)
        {
            std::cout << "\n  Data saved. Goodbye!\n\n";
            break;
        }
        else if (choice == 1)
            studentMenu(mgr);
        else if (choice == 2)
            gradeMenu(mgr);
        else if (choice == 3)
            searchMenu(mgr);
        else if (choice == 4)
            reportsMenu(mgr);
        else if (choice == 5)
        {
            std::string filename = "data/export.csv";
            if (mgr.exportToCSV(filename))
                std::cout << "\n  [+] Exported to: " << filename << "\n";
            else
                std::cout << "\n  [!] Export failed.\n";
            pauseScreen();
        }
    }

    return 0;
}
