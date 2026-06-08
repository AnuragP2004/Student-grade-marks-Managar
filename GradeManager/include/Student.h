#pragma once
#include <string>
#include <vector>
#include <map>

class Student {
private:
    int id;
    std::string name;
    std::string rollNumber;
    std::map<std::string, double> grades;  // subject -> grade

public:
    Student() : id(0), name(""), rollNumber("") {}
    Student(int id, const std::string& name, const std::string& rollNumber);

    // Getters
    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getRollNumber() const { return rollNumber; }
    std::map<std::string, double> getGrades() const { return grades; }

    // Setters
    void setName(const std::string& name) { this->name = name; }

    // Grade operations
    void addGrade(const std::string& subject, double grade);
    void updateGrade(const std::string& subject, double grade);
    bool removeGrade(const std::string& subject);
    double getGrade(const std::string& subject) const;

    // Calculated values
    double calculateAverage() const;
    double calculateGPA() const;
    std::string getLetterGrade(double grade) const;
    std::string getOverallGrade() const;

    // Display
    void display() const;
    void displayGrades() const;

    // Serialization
    std::string serialize() const;
    static Student deserialize(const std::string& data);
};
