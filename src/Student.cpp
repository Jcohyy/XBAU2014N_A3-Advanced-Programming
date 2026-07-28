#include "../include/Student.h"

std::ostream& operator<<(std::ostream& out, const Student& s)
{
    out << s.getId() << "\t";
    out << s.getName();

    return out;
}

Student Student::fromString(const std::string& line)
{
    std::stringstream ss(line);
    std::string id, name;

    getline(ss, id, ';');
    getline(ss, name, ';');

    return Student(id, name);
}

void Student::addMark(const Marks& m)
{
    marksList.push_back(m);
}

void Student::printAllMarks(){
    std::cout << std::left << std::setw(12) << "Course"
        << std::setw(11) << "Component"
        << "Marks Obtained\n";
    for(const Marks& marks : marksList){
        std::cout << std::left << std::setw(12) << marks.getCourseCode()
            << std::setw(11) << marks.getComponentId()
            << marks.getMarks() << std::endl;
    }
}

bool Student::hasMarks(){
    if(marksList.empty()){
        return false;
    }
    return true;
}

int Student::getMarksIndex(const std::string& targetCourse, const std::string& targetComponent){
    for(int i=0; i<marksList.size(); i++){
        if(targetCourse == marksList.at(i).getCourseCode() &&
           targetComponent == marksList.at(i).getComponentId()){
            return i;
        }
    }
    return -1;
}

void Student::editMark(int index, int newMarks){
    marksList.at(index).setMarks(newMarks);
}







