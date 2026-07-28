#include "../include/utils.h"
#include "../include/Student.h"
#include "../include/Marks.h"
#include "../include/Course.h"
#include "../include/Component.h"
#include "../include/Statistics.h"

using namespace std;

static vector<Student> studentList;
static vector<Course> courseList;

//sample default grade scheme
std::vector<GradeBoundary> getDefaultGradeScheme(){
    return{
        {85, "A+", 4.00, "High Distinction"},
        {80, "A", 4.00, "Distinction"},
        {75, "A-", 3.67, "Good"},
        {70, "B+", 3.33, "High Credit"},
        {65, "B", 3.00, "Credit"},
        {60, "B-", 2.67, "Satisfactory"},
        {55, "C+", 2.33, "Commendable Pass"},
        {50, "C", 2.00, "Pass"},
        {40, "D", 1.00, "Marginal Fail"},
        {0, "F", 0.00, "Fail"}
    };
}

//{ 0. file input
void readStudentFile()
{
    ifstream inFile(STUDENT_FILE);

    if (!inFile){
        cout << "Error: Could not open file \"" << STUDENT_FILE << "\"" << endl;
        return;
    }

    string line;

    while (getline(inFile, line)){
        if (line.empty())
            continue;
        studentList.push_back(Student::fromString(line)); //vector
    }
    cout << "Successfully read file \"" << STUDENT_FILE << "\"" << endl;
}

void readMarksFile() //+assigns marks to students
{
    ifstream inFile(MARKS_FILE);

    if (!inFile){
        cout << "Error: Could not open file \"" << MARKS_FILE << "\"" << endl;
        return;
    }

    string line;

    while (getline(inFile, line)){
        if (line.empty())
            continue;

        string studentId;

        Marks mark = Marks::fromString(line, studentId); //returns student id
        bool found = false;
        //find the student and add mark obj to student obj
        for (Student& student : studentList){
            if (student.getId() == studentId)
            {
                student.addMark(mark);
                found = true;
                break;
            }
        }

        if(!found){
            cout << "Error: Cannot find student Id: \"" << studentId << "\" to add marks." << endl;
        }
    }
    cout << "Successfully read file \"" << MARKS_FILE << "\"" << endl;
}

void readCourseFile()
{
    ifstream inFile(COURSE_FILE);

    if (!inFile){
        cout << "Error: Could not open file \"" << COURSE_FILE << "\"" << endl;
        return;
    }

    string line;

    while (getline(inFile, line)){
        if (line.empty())
            continue;

        Course course = Course::fromString(line);
        course.setGradeScheme(getDefaultGradeScheme()); //add new grade scheme
        courseList.push_back(course); //vector
    }
    cout << "Successfully read file \"" << COURSE_FILE << "\"" << endl;
}

void readComponentFile() //+assigns marks to students
{
    ifstream inFile(COMPONENT_FILE);

    if (!inFile){
        cout << "Error: Could not open file \"" << COMPONENT_FILE << "\"" << endl;
        return;
    }

    string line;

    while (getline(inFile, line)){
        if (line.empty())
            continue;

        string courseCode;

        Component component = Component::fromString(line, courseCode); //returns course code
        bool found = false;
        //find the course and add component obj to course obj
        for (Course& course : courseList){
            if (course.getCourseCode() == courseCode){
                course.addComponent(component);
                found = true;
                break;
            }
        }

        if(!found){
            cout << "Error: Cannot find course code: \"" << courseCode << "\" to add component." << endl;
        }
    }
    cout << "Successfully read file \"" << COMPONENT_FILE << "\"" << endl;
}

void readAllFiles() //read all files provided and adds composition
{
    readStudentFile();
    readMarksFile();
    readCourseFile();
    readComponentFile();
}
//}

//{ 0. file output
void writeStudentFile(){
    ofstream outFile(STUDENT_FILE);

    if (!outFile){
        cout << "Error: Could not open file \"" << STUDENT_FILE << "\"" << endl;
        return;
    }

    for (Student& student : studentList){
        outFile << student.getId() << ";"
                << student.getName()
                << endl;
    }

    cout << "Successfully written file \""
         << STUDENT_FILE << "\"" << endl;
}

void writeMarksFile(){
    ofstream outFile(MARKS_FILE);

    if (!outFile){
        cout << "Error: Could not open file \"" << MARKS_FILE << "\"" << endl;
        return;
    }

    for (const Student& student : studentList){
        for (const Marks& marks : student.getMarksList()){
            outFile << student.getId() << ";"
                    << marks.getCourseCode() << ";"
                    << marks.getComponentId() << ";"
                    << marks.getMarks()
                    << endl;
        }
    }

    cout << "Successfully written file \""
         << MARKS_FILE << "\"" << endl;
}

void writeCourseFile(){
    ofstream outFile(COURSE_FILE);

    if (!outFile){
        cout << "Error: Could not open file \"" << COURSE_FILE << "\"" << endl;
        return;
    }

    for (const Course& course : courseList){
        outFile << course.getCourseCode() << ";"
                << course.getCourseName() << ";"
                << course.getCreditHour()
                << endl;
    }

    cout << "Successfully written file \""
         << COURSE_FILE << "\"" << endl;
}

void writeComponentFile(){
    ofstream outFile(COMPONENT_FILE);

    if (!outFile){
        cout << "Error: Could not open file \"" << COMPONENT_FILE << "\"" << endl;
        return;
    }

    for (const Course& course : courseList){
        for (const Component& component : course.getComponentList()){
            outFile << course.getCourseCode() << ";"
                    << component.getComponentID() << ";"
                    << component.getComponentName() << ";"
                    << component.getMaxMarks() << ";"
                    << component.getWeightage()
                    << endl;
        }
    }

    cout << "Successfully written file \""
         << COMPONENT_FILE << "\"" << endl;
}

void saveAllFiles() //save all the files
{
    writeStudentFile();
    writeMarksFile();
    writeCourseFile();
    writeComponentFile();
}
//}

//{ 1. student generic
void printStudentList(){
    cout << "\nSTUDENT LIST\n" << PRINT_DIVIDER2 << endl;
    cout << left << setw(6) << "No. |" << setw(10) << "ID" << "Name\n";
    cout << PRINT_DIVIDER2 << endl;

    for (size_t i=0; i<studentList.size(); i++){
        string label = to_string(i+1)+".";
        cout << left << setw(4) << label << "| ";
        cout << studentList.at(i) << endl;
    }
    cout << endl;
}

void printStudentDetails(int studentIndex){
    cout << left << setw(8) << "ID" << "Name\n";
    cout << studentList.at(studentIndex) << endl << PRINT_DIVIDER2 << endl;

    if (studentList.at(studentIndex).hasMarks()){ //if marks exist
        studentList.at(studentIndex).printAllMarks();
    }else{
        cout << "Student has no marks records.\n";
    }
}

int getStudentIndexfromId(const string& studentId){ //return index of student
    for(size_t i=0;i<studentList.size();i++){
        if(studentId == studentList.at(i).getId()){
            return i;
        }
    }
    return -1;
}
//}

//{ 2. course generic
void printCourseList(){
    cout << "\nCOURSE LIST\n" << PRINT_DIVIDER2 << endl;
    cout << left << setw(6) << "No. |" << setw(11) << "Code"
        << setw(30)<< "Name" << "Credit Hour\n" ;
    cout << PRINT_DIVIDER2 << endl;
    for (size_t i=0; i<courseList.size(); i++){
        string label = to_string(i+1)+".";
        cout << left << setw(4) << label << "| ";
        cout << courseList.at(i) << endl;
    }
    cout << endl;
}

void printCourseDetails(int courseIndex){
    cout << "\nCOURSE DETAILS\n" << PRINT_DIVIDER2 << endl;
    cout << left << setw(11) << "Code"
        << setw(30)<< "Name" << "Credit Hour\n";
    cout << courseList.at(courseIndex) << endl << PRINT_DIVIDER2 << endl;

    if (courseList.at(courseIndex).hasComponents()){ //if components exist
        courseList.at(courseIndex).printAllComponents();
    }else{
        cout << "Course has no components records.\n";
    }
}

int getCourseIndexfromCode(const string& courseCode){ //return index of course
    for(size_t i=0;i<courseList.size();i++){
        if(courseCode == courseList.at(i).getCourseCode()){
            return i;
        }
    }
    return -1;
}
//}

//{ 3. marks manip
//3.1 enter
bool courseHasComponents(int courseIndex){
    if(courseList.at(courseIndex).hasComponents()){
        return true;
    }
    return false;
}

int getComponentIndexfromCourse(int courseIndex, const string& componentID){ //return index of component
    return courseList.at(courseIndex).getComponentIndex(componentID);
}

void addMarksToStudent(int studentIndex, const string& courseCode, const string& componentID, int marksObtained){
    Marks mark = Marks(courseCode, componentID, marksObtained);
    studentList.at(studentIndex).addMark(mark);
    cout << "\nSuccessfully added marks to student.\n";
}

int getComponentMaxMarks(int courseIndex, int componentIndex){
    const Component& component = courseList.at(courseIndex).getComponentList().at(componentIndex);
    return component.getMaxMarks();
}

//3.2 update
bool studentHasMarks(int studentIndex){
    if(studentList.at(studentIndex).hasMarks()){
        return true;
    }
    return false;
}

//returns index of course/component to update
int getStudentMarksIndex(int studentIndex, const string& targetCourse, const string& targetComponent){
    return studentList.at(studentIndex).getMarksIndex(targetCourse, targetComponent); //returns -1 if not exist
}

void editMarksToStudent(int studentIndex, int markIndex, int newMark){;
    studentList.at(studentIndex).editMark(markIndex, newMark);
    cout << "\nSuccessfully updated marks to student.\n";
}

//}

//{ 4. course manip
void editCreditHour(int courseIndex, int inputHour){
    courseList.at(courseIndex).setCreditHour(inputHour);
}

//4.2 add
bool isCourseMaxWeightage(int courseIndex){
    int totalWeightage = courseList.at(courseIndex).getTotalComponentsWeightage();
    if(totalWeightage >= 100){
        return true;
    }
    return false;
}

bool isCourseMaxWeightagePlusInput(int courseIndex, int inputWeightage){
    int totalWeightage = courseList.at(courseIndex).getTotalComponentsWeightage() + inputWeightage;
    if(totalWeightage > 100){
        return true;
    }
    return false;
}

void addComponentsToCourse(int courseIndex, const std::string& componentId, const std::string& componentName, int maxMarks, int weightage){
    Component component = Component(componentId, componentName, maxMarks, weightage);
    courseList.at(courseIndex).addComponent(component);
    cout << "\nSuccessfully added component to course.\n";

}

//4.3 edit
void getExistingComponentValue(int courseIndex, int componentIndex, std::string& componentId,
                                std::string& componentName, int& maxMarks, int& weightage){
    const Component& component = courseList.at(courseIndex).getComponentList().at(componentIndex);
    componentId = component.getComponentID();
    componentName = component.getComponentName();
    maxMarks = component.getMaxMarks();
    weightage = component.getWeightage();
}

bool isCourseMaxWeightageMinusSelfPlusInput(int courseIndex, int componentIndex, int inputWeightage){
    const Component& component = courseList.at(courseIndex).getComponentList().at(componentIndex);
    int totalWeightage = courseList[courseIndex].getTotalComponentsWeightage() + inputWeightage
        - component.getWeightage();
    if(totalWeightage > 100){
        return true;
    }
    return false;
}

void editComponentsToCourse(int courseIndex, int componentIndex, const std::string& componentId,
                            const std::string& componentName, int maxMarks, int weightage){
    courseList.at(courseIndex).editComponent(componentIndex, componentId, componentName, maxMarks, weightage);
    cout << "\nSuccessfully edited component to course.\n";
}

//}

//{ 5. report
void calculateGrade(double mark, const vector<GradeBoundary>& scheme, //calculate grade based off the markoff for grade
                    string& grade, double& gpa, string& remarks){
    for (const GradeBoundary& boundary : scheme){
        if (mark >= boundary.getMinimumMark()){
            grade = boundary.getGrade();
            gpa = boundary.getGPA();
            remarks = boundary.getRemarks();
            return;
        }
    }
}

//4.4 course grade distribution report
void generateCourseGradeDistrib(int courseIndex){
    vector<string> grades;
    vector<double> marks;
    string courseCode = courseList.at(courseIndex).getCourseCode();

    for(const Student& student : studentList){
        const vector<Marks>& marksList = student.getMarksList();

        double totalWeighted = 0;
        bool hasCourseMarks = false;

        //find student's marks for this course
        for(const Marks& mark : marksList){
            if(mark.getCourseCode() == courseCode){
                hasCourseMarks = true;
                int componentIndex = getComponentIndexfromCourse(courseIndex, mark.getComponentId());
                int weightage = courseList.at(courseIndex).getComponentList().at(componentIndex).getWeightage();
                totalWeighted += mark.getMarks()*(weightage/100.0);
            }
        }

        if(!hasCourseMarks){ //if student does not have marks
            continue;
        }

        //get grades
        string grade;
        string remarks;
        double gpa;

        calculateGrade(totalWeighted, courseList.at(courseIndex).getGradeScheme(),
                       grade, gpa, remarks);

        grades.push_back(grade);
        marks.push_back(totalWeighted);
    }

    //1. grade distribution
    cout << "\nGrade Distribution\n";
    cout << PRINT_DIVIDER2 << endl;

    if(grades.empty()){
        cout << "No student records found for this course.\n";
        return;
    }

    auto distribution = Statistics<string>::frequency(grades);

    for(auto& pair : distribution){
        cout << pair.first << " : "
            << pair.second<< " students\n";
    }

    //2. generate statistics
    cout << "\nStatistics\n" << PRINT_DIVIDER2 << endl;

    cout << "Highest Mark: "
         << Statistics<double>::highest(marks)
         << endl;

    cout << "Lowest Mark: "
         << Statistics<double>::lowest(marks)
         << endl;

    cout << "Average Mark: "
         << Statistics<double>::average(marks)
         << endl;

    cout << "Standard Deviation: "
         << Statistics<double>::standardDeviation(marks)
         << endl;

}

//5
void generateReport(int studentIndex){
    const vector<Marks>& marksList = studentList.at(studentIndex).getMarksList();

    double totalGradePoint = 0;
    int totalCreditHour = 0;

    std::vector<double> courseTotalWeighted(courseList.size(), 0.0);
    std::vector<int> uniqueCourseIndex;
    std::vector<double> allCourseMarks;

    cout << endl << PRINT_DIVIDER;
    cout << "\nSTUDENT REPORT\n\nMarks (All Components)\n" << PRINT_DIVIDER2 << endl;
    cout << left << setw(12) << "Course" << setw(11) << "Component"
        << setw(7) << "Marks" << setw(11) << "Weightage" << "Wtd. Marks\n";

    //1. calculate all marks in student
    for(const Marks& marks : marksList){

        //get all necessary data
        int courseIndex = getCourseIndexfromCode(marks.getCourseCode());
        int componentIndex = getComponentIndexfromCourse(courseIndex, marks.getComponentId());
        int weightage = courseList.at(courseIndex).getComponentList().at(componentIndex).getWeightage();

        //calculate weightage
        double weighted = marks.getMarks() * (weightage/100.0);
        courseTotalWeighted.at(courseIndex) += weighted;

        //add each unique course once
        bool exists = false;
        for(int index : uniqueCourseIndex){
            if(index == courseIndex){
                exists = true;
                break;
            }
        }

        //if it is not found, add it
        if(!exists){
            uniqueCourseIndex.push_back(courseIndex);
        }

        cout << left << setw(12) << marks.getCourseCode()
            << setw(11) << marks.getComponentId()
            << setw(7) << marks.getMarks()
            << setw(11) << weightage << weighted << endl;
    }

    //2. calculate grades by each unique course
    cout << "\nGrades (Filtered by Course)\n" << PRINT_DIVIDER2 << endl;
    cout << setw(12) << "Course" << setw(12) << "Wtd. Marks"
        << setw(8) << "Grade" << setw(7) << "GPA" << "Remarks\n" ;
    for(int courseIndex : uniqueCourseIndex){
        double finalMark = courseTotalWeighted.at(courseIndex);

        allCourseMarks.push_back(finalMark); // store marks for statistics

        string grade, remarks;
        double gpa;

        //get grade, gpa, remarks
        calculateGrade(finalMark, courseList.at(courseIndex).getGradeScheme(),
                       grade, gpa, remarks);

        int creditHour = courseList.at(courseIndex).getCreditHour();

        // CGPA calculation
        totalGradePoint += gpa * creditHour;
        totalCreditHour += creditHour;

        cout << setw(12) << courseList.at(courseIndex).getCourseCode()
            << setw(12) << courseTotalWeighted.at(courseIndex)
            << setw(8) << grade << setw(7) << gpa
            << remarks << endl;

    }

    //3. calculate cgpa
    double cgpa = totalGradePoint / totalCreditHour;

    cout << "\nCGPA: " << fixed << setprecision(2) << cgpa << endl;

    //4. generate statistics
    cout << "\nStatistics\n" << PRINT_DIVIDER2 << endl;

    cout << "Highest Mark: "
         << Statistics<double>::highest(allCourseMarks)
         << endl;

    cout << "Lowest Mark: "
         << Statistics<double>::lowest(allCourseMarks)
         << endl;

    cout << "Average Mark: "
         << Statistics<double>::average(allCourseMarks)
         << endl;

    cout << "Standard Deviation: "
         << Statistics<double>::standardDeviation(allCourseMarks)
         << endl;
}
