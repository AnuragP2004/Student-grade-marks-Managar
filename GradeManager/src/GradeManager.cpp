#include "../include/GradeManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <stdexcept>

GradeManager::GradeManager(const std::string &dataFile)
    : dataFile(dataFile), nextId(1)
{
    loadFromFile();
}

int GradeManager::findStudentIndex(int id) const
{
    for (int i = 0; i < (int)students.size(); i++)
    {
        if (students[i].getId() == id)
            return i;
    }
    return -1;
}

int GradeManager::findStudentByRoll(const std::string &roll) const
{
    for (int i = 0; i < (int)students.size(); i++)
    {
        if (students[i].getRollNumber() == roll)
            return i;
    }
    return -1;
}

bool GradeManager::isValidGrade(double grade) const
{
    return grade >= 0.0 && grade <= 100.0;
}

bool GradeManager::isValidRollNumber(const std::string &roll) const
{
    return !roll.empty() && roll.length() <= 20;
}

bool GradeManager::addStudent(const std::string &name, const std::string &rollNumber)
{
    if (name.empty() || !isValidRollNumber(rollNumber))
        return false;
    if (findStudentByRoll(rollNumber) != -1)
    {
        std::cout << "  [!] Roll number already exists.\n";
        return false;
    }
    students.emplace_back(nextId++, name, rollNumber);
    saveToFile();
    return true;
}

bool GradeManager::removeStudent(int id)
{
    int idx = findStudentIndex(id);
    if (idx == -1)
        return false;
    students.erase(students.begin() + idx);
    saveToFile();
    return true;
}

bool GradeManager::updateStudentName(int id, const std::string &newName)
{
    int idx = findStudentIndex(id);
    if (idx == -1 || newName.empty())
        return false;
    students[idx].setName(newName);
    saveToFile();
    return true;
}

Student *GradeManager::getStudent(int id)
{
    int idx = findStudentIndex(id);
    return (idx != -1) ? &students[idx] : nullptr;
}

Student *GradeManager::getStudentByRoll(const std::string &roll)
{
    int idx = findStudentByRoll(roll);
    return (idx != -1) ? &students[idx] : nullptr;
}

bool GradeManager::addGrade(int studentId, const std::string &subject, double grade)
{
    if (!isValidGrade(grade))
        return false;
    Student *s = getStudent(studentId);
    if (!s)
        return false;
    s->addGrade(subject, grade);
    saveToFile();
    return true;
}

bool GradeManager::updateGrade(int studentId, const std::string &subject, double grade)
{
    if (!isValidGrade(grade))
        return false;
    Student *s = getStudent(studentId);
    if (!s)
        return false;
    s->updateGrade(subject, grade);
    saveToFile();
    return true;
}

bool GradeManager::removeGrade(int studentId, const std::string &subject)
{
    Student *s = getStudent(studentId);
    if (!s)
        return false;
    bool result = s->removeGrade(subject);
    if (result)
        saveToFile();
    return result;
}

std::vector<Student> GradeManager::searchByName(const std::string &query) const
{
    std::vector<Student> results;
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    for (const auto &s : students)
    {
        std::string lowerName = s.getName();
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
        if (lowerName.find(lowerQuery) != std::string::npos)
        {
            results.push_back(s);
        }
    }
    return results;
}

std::vector<Student> GradeManager::getTopStudents(int n) const
{
    std::vector<Student> sorted = students;
    std::sort(sorted.begin(), sorted.end(), [](const Student &a, const Student &b)
              { return a.calculateAverage() > b.calculateAverage(); });
    if ((int)sorted.size() > n)
        sorted.resize(n);
    return sorted;
}

std::vector<Student> GradeManager::getStudentsByGrade(const std::string &subject, double minGrade) const
{
    std::vector<Student> results;
    for (const auto &s : students)
    {
        double g = s.getGrade(subject);
        if (g >= minGrade)
            results.push_back(s);
    }
    return results;
}

std::vector<Student> GradeManager::getFailingStudents(double passMark) const
{
    std::vector<Student> results;
    for (const auto &s : students)
    {
        if (s.calculateAverage() < passMark)
            results.push_back(s);
    }
    return results;
}

double GradeManager::getClassAverage() const
{
    if (students.empty())
        return 0.0;
    double total = 0.0;
    for (const auto &s : students)
        total += s.calculateAverage();
    return total / students.size();
}

double GradeManager::getSubjectAverage(const std::string &subject) const
{
    double total = 0.0;
    int count = 0;
    for (const auto &s : students)
    {
        double g = s.getGrade(subject);
        if (g >= 0)
        {
            total += g;
            count++;
        }
    }
    return count > 0 ? total / count : 0.0;
}

Student GradeManager::getTopperOf(const std::string &subject) const
{
    Student topper;
    double maxGrade = -1;
    for (const auto &s : students)
    {
        double g = s.getGrade(subject);
        if (g > maxGrade)
        {
            maxGrade = g;
            topper = s;
        }
    }
    return topper;
}

void GradeManager::displayAllStudents() const
{
    if (students.empty())
    {
        std::cout << "  No students found.\n";
        return;
    }
    std::cout << "\n  " << std::string(70, '-') << "\n";
    std::cout << "  " << std::left
              << std::setw(5) << "ID"
              << std::setw(25) << "Name"
              << std::setw(15) << "Roll No."
              << std::setw(10) << "Average"
              << std::setw(8) << "GPA"
              << "Grade\n";
    std::cout << "  " << std::string(70, '-') << "\n";
    for (const auto &s : students)
    {
        std::cout << "  ";
        s.display();
    }
    std::cout << "  " << std::string(70, '-') << "\n";
    std::cout << "  Total Students: " << students.size()
              << "  |  Class Average: " << std::fixed << std::setprecision(2) << getClassAverage() << "\n\n";
}

void GradeManager::displayClassReport() const
{
    std::cout << "\n  +============================================+\n";
    std::cout << "  |          CLASS PERFORMANCE REPORT          |\n";
    std::cout << "  +============================================+\n";
    std::cout << "  |  Total Students  : " << std::setw(24) << students.size() << "|\n";
    std::cout << "  |  Class Average   : " << std::setw(23) << std::fixed << std::setprecision(2) << getClassAverage() << " |\n";

    auto failing = getFailingStudents();
    int passing = students.size() - failing.size();
    double passRate = students.empty() ? 0 : (double)passing / students.size() * 100;
    std::cout << "  |  Passing         : " << std::setw(24) << passing << "|\n";
    std::cout << "  |  Failing         : " << std::setw(24) << failing.size() << "|\n";
    std::cout << "  |  Pass Rate       : " << std::setw(22) << std::fixed << std::setprecision(1) << passRate << "% |\n";
    std::cout << "  +============================================+\n";
}

void GradeManager::displayRankings() const
{
    std::vector<Student> sorted = students;
    std::sort(sorted.begin(), sorted.end(), [](const Student &a, const Student &b)
              { return a.calculateAverage() > b.calculateAverage(); });

    std::cout << "\n  === CLASS RANKINGS ===\n";
    std::cout << "  " << std::string(55, '-') << "\n";
    std::cout << "  " << std::setw(5) << "Rank" << std::setw(25) << "Name"
              << std::setw(12) << "Average" << "Grade\n";
    std::cout << "  " << std::string(55, '-') << "\n";

    int rank = 1;
    for (const auto &s : sorted)
    {
        std::cout << "  #" << std::left << std::setw(4) << rank++
                  << std::setw(25) << s.getName()
                  << std::setw(12) << std::fixed << std::setprecision(2) << s.calculateAverage()
                  << s.getOverallGrade() << "\n";
    }
    std::cout << "  " << std::string(55, '-') << "\n";
}

bool GradeManager::saveToFile() const
{
    std::ofstream file(dataFile);
    if (!file.is_open())
        return false;
    file << nextId << "\n";
    for (const auto &s : students)
    {
        file << s.serialize() << "\n";
    }
    return true;
}

bool GradeManager::loadFromFile()
{
    std::ifstream file(dataFile);
    if (!file.is_open())
        return false;

    std::string line;
    std::getline(file, line);
    if (!line.empty())
        nextId = std::stoi(line);

    students.clear();
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            try
            {
                students.push_back(Student::deserialize(line));
            }
            catch (...)
            {
            }
        }
    }
    return true;
}

bool GradeManager::exportToCSV(const std::string &filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "ID,Name,Roll Number,Average,GPA,Grade\n";
    for (const auto &s : students)
    {
        file << s.getId() << ","
             << s.getName() << ","
             << s.getRollNumber() << ","
             << std::fixed << std::setprecision(2) << s.calculateAverage() << ","
             << s.calculateGPA() << ","
             << s.getOverallGrade() << "\n";
    }
    return true;
}
