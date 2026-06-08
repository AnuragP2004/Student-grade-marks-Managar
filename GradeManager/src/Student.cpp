#include "../include/Student.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <numeric>
#include <algorithm>

Student::Student(int id, const std::string &name, const std::string &rollNumber)
    : id(id), name(name), rollNumber(rollNumber) {}

void Student::addGrade(const std::string &subject, double grade)
{
    grades[subject] = grade;
}

void Student::updateGrade(const std::string &subject, double grade)
{
    grades[subject] = grade;
}

bool Student::removeGrade(const std::string &subject)
{
    return grades.erase(subject) > 0;
}

double Student::getGrade(const std::string &subject) const
{
    auto it = grades.find(subject);
    return (it != grades.end()) ? it->second : -1.0;
}

double Student::calculateAverage() const
{
    if (grades.empty())
        return 0.0;
    double total = 0.0;
    for (const auto &g : grades)
        total += g.second;
    return total / grades.size();
}

double Student::calculateGPA() const
{
    double avg = calculateAverage();
    if (avg >= 90)
        return 4.0;
    if (avg >= 80)
        return 3.5;
    if (avg >= 70)
        return 3.0;
    if (avg >= 60)
        return 2.5;
    if (avg >= 50)
        return 2.0;
    if (avg >= 40)
        return 1.0;
    return 0.0;
}

std::string Student::getLetterGrade(double grade) const
{
    if (grade >= 90)
        return "A+";
    if (grade >= 80)
        return "A";
    if (grade >= 70)
        return "B";
    if (grade >= 60)
        return "C";
    if (grade >= 50)
        return "D";
    if (grade >= 40)
        return "E";
    return "F";
}

std::string Student::getOverallGrade() const
{
    return getLetterGrade(calculateAverage());
}

void Student::display() const
{
    std::cout << std::left
              << std::setw(5) << id
              << std::setw(25) << name
              << std::setw(15) << rollNumber
              << std::setw(10) << std::fixed << std::setprecision(2) << calculateAverage()
              << std::setw(8) << calculateGPA()
              << getOverallGrade()
              << "\n";
}

void Student::displayGrades() const
{
    std::cout << "\n  +==========================================+\n";
    std::cout << "  |  Student: " << std::left << std::setw(32) << name << "|\n";
    std::cout << "  |  Roll No: " << std::left << std::setw(32) << rollNumber << "|\n";
    std::cout << "  +==========================================+\n";
    std::cout << "  |  " << std::setw(22) << "Subject" << std::setw(10) << "Marks" << std::setw(10) << "Grade" << "|\n";
    std::cout << "  +==========================================+\n";

    for (const auto &g : grades)
    {
        std::cout << "  |  " << std::left << std::setw(22) << g.first
                  << std::setw(10) << std::fixed << std::setprecision(1) << g.second
                  << std::setw(10) << getLetterGrade(g.second)
                  << "|\n";
    }

    std::cout << "  +==========================================+\n";
    std::cout << "  |  " << std::setw(22) << "Average"
              << std::setw(10) << std::fixed << std::setprecision(2) << calculateAverage()
              << std::setw(10) << getOverallGrade()
              << "|\n";
    std::cout << "  |  " << std::setw(22) << "GPA"
              << std::setw(10) << std::fixed << std::setprecision(1) << calculateGPA()
              << std::setw(10) << " "
              << "|\n";
    std::cout << "  +==========================================+\n";
}

std::string Student::serialize() const
{
    std::ostringstream oss;
    oss << id << "|" << name << "|" << rollNumber << "|";
    for (const auto &g : grades)
    {
        oss << g.first << ":" << g.second << ";";
    }
    return oss.str();
}

Student Student::deserialize(const std::string &data)
{
    std::istringstream iss(data);
    std::string token;
    Student s;

    std::getline(iss, token, '|');
    s.id = std::stoi(token);
    std::getline(iss, token, '|');
    s.name = token;
    std::getline(iss, token, '|');
    s.rollNumber = token;

    std::string gradesStr;
    std::getline(iss, gradesStr);
    std::istringstream gStream(gradesStr);
    std::string entry;
    while (std::getline(gStream, entry, ';'))
    {
        if (entry.empty())
            continue;
        auto colon = entry.find(':');
        if (colon != std::string::npos)
        {
            std::string subject = entry.substr(0, colon);
            double grade = std::stod(entry.substr(colon + 1));
            s.grades[subject] = grade;
        }
    }
    return s;
}
