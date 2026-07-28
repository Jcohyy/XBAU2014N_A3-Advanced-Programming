#pragma once

#include "Person.h"
#include "Marks.h"
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <ostream>
#include <vector>

class Student : public Person{ //person has id, name
private:
    std::vector<Marks> marksList;

public:
    //constructor/destructor
    Student(): Person(){}
    Student(std::string id,std::string name): Person(id, name){}
    ~Student(){}

    //getter
    const std::vector<Marks>& getMarksList()const {return marksList;}

    //friend function / operator overload
    friend std::ostream& operator<<(std::ostream&, const Student&);

    //functions
    static Student fromString(const std::string&);
    void addMark(const Marks&);
    void printAllMarks();
    bool hasMarks();
    int getMarksIndex(const std::string&, const std::string&);
    void editMark(int, int);
};
