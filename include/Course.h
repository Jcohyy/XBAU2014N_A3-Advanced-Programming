#pragma once

#include "Component.h"
#include "GradeBoundary.h"
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <vector>

class Course{
private:
    std::vector<Component> componentList;
    std::vector<GradeBoundary> gradeScheme;

    std::string courseCode;
    std::string courseName;
    int creditHour;

public:
    //constructor/destructor
    Course():courseCode(""),courseName(""),creditHour(0){}
    Course(std::string cc, std::string cn, int ch):
        courseCode(cc), courseName(cn), creditHour(ch){}
    ~Course(){}

    //getters/setters
    const std::string& getCourseCode()const {return courseCode;}
    const std::string& getCourseName()const {return courseName;}
    int getCreditHour()const {return creditHour;}
    void setCreditHour(int newHour) {creditHour = newHour;}
    const std::vector<Component>& getComponentList()const {return componentList;}
    const std::vector<GradeBoundary>& getGradeScheme()const {return gradeScheme;}
    void setGradeScheme(const std::vector<GradeBoundary>& scheme){gradeScheme = scheme;}

    //friend function / operator overload
    friend std::ostream& operator<<(std::ostream&, const Course&);

    //functions
    static Course fromString(const std::string&);
    void addComponent(const Component&);
    void printAllComponents();
    bool hasComponents();
    int getComponentIndex(const std::string&);
    int getTotalComponentsWeightage();
    void editComponent(int, const std::string&, const std::string&, int, int);
};
