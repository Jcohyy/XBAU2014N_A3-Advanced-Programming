#include "../include/Course.h"

std::ostream& operator<<(std::ostream& out, const Course& c)
{
    out << std:: left << std::setw(11) << c.getCourseCode()
        << std::setw(30) << c.getCourseName()
        << c.getCreditHour();

    return out;
}

Course Course::fromString(const std::string& line)
{
    std::stringstream ss(line);
    std::string cc, cn, ch;

    getline(ss, cc, ';');
    getline(ss, cn, ';');
    getline(ss, ch, ';');

    return Course(cc, cn, std::stoi(ch));
}

void Course::addComponent(const Component& c)
{
    componentList.push_back(c);
}

void Course::printAllComponents(){
    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(15) << "Name"
        << std::setw(15) << "Maximum Marks"
        << "Weightage\n";
    for(const Component& component : componentList){
        std::cout << std::left << std::setw(5) << component.getComponentID()
            << std::setw(15) << component.getComponentName()
            << std::setw(15) << component.getMaxMarks()
            << component.getWeightage() << std::endl;
    }
}

bool Course::hasComponents(){
    if(componentList.empty()){
        return false;
    }
    return true;
}

int Course::getComponentIndex(const std::string& componentID){
    for(int i=0; i<componentList.size(); i++){
        if(componentID == componentList.at(i).getComponentID()){
            return i;
        }
    }
    return -1;
}

int Course::getTotalComponentsWeightage(){
    int totalWeightage = 0;
    for(const Component& component : componentList){
        totalWeightage += component.getWeightage();
    }
    return totalWeightage;
}

void Course::editComponent(int index, const std::string& cid, const std::string& cname, int marks, int weight){
    componentList.at(index).setComponentID(cid);
    componentList.at(index).setComponentName(cname);
    componentList.at(index).setMaxMarks(marks);
    componentList.at(index).setWeightage(weight);
}
