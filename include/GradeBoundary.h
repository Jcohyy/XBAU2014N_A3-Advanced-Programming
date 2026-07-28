#pragma once

#include <string>

class GradeBoundary{
private:
    double minimumMark;
    std::string grade;
    double gpa;
    std::string remarks;

public:
    //constructor
    GradeBoundary(double minimumMark, std::string grade, double gpa, std::string remarks)
        : minimumMark(minimumMark), grade(grade), gpa(gpa), remarks(remarks){}

    //getters
    double getMinimumMark() const {return minimumMark;}
    std::string getGrade() const {return grade;}
    double getGPA() const {return gpa;}
    std::string getRemarks() const {return remarks;}
};

