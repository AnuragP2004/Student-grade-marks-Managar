#pragma once
#include "Student.h"
#include <vector>
#include <string>
#include <functional>

class GradeManager {
private:
    std::vector<Student> students;
    std::string dataFile;
    int nextId;

    // Helper methods
    int findStudentIndex(int id) const;
    int findStudentByRoll(const std::string& roll) const;
    void sortByName();
    void sortByAverage();
    bool isValidGrade(double grade) const;
    bool isValidRollNumber(const std::string& roll) const;

public:
    GradeManager(const std::string& dataFile = "data/students.dat");

    // CRUD Operations
    bool addStudent(const std::string& name, const std::string& rollNumber);
    bool removeStudent(int id);
    bool updateStudentName(int id, const std::string& newName);
    Student* getStudent(int id);
    Student* getStudentByRoll(const std::string& roll);

    // Grade Operations
    bool addGrade(int studentId, const std::string& subject, double grade);
    bool updateGrade(int studentId, const std::string& subject, double grade);
    bool removeGrade(int studentId, const std::string& subject);

    // Search & Filter
    std::vector<Student> searchByName(const std::string& query) const;
    std::vector<Student> getTopStudents(int n) const;
    std::vector<Student> getStudentsByGrade(const std::string& subject, double minGrade) const;
    std::vector<Student> getFailingStudents(double passMark = 40.0) const;

    // Analytics
    double getClassAverage() const;
    double getSubjectAverage(const std::string& subject) const;
    Student getTopperOf(const std::string& subject) const;
    void displayClassReport() const;
    void displaySubjectReport(const std::string& subject) const;
    void displayRankings() const;

    // File I/O
    bool saveToFile() const;
    bool loadFromFile();
    bool exportToCSV(const std::string& filename) const;

    // Display
    void displayAllStudents() const;
    int getStudentCount() const { return students.size(); }
};
