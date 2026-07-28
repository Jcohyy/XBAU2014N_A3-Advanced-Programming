#include "../include/GradePolicy.h"

//calculates
void GradePolicy::calculateGrade(double mark, const std::vector<GradeBoundary>& scheme,
                                 std::string& grade, double& gpa, std::string& remarks){
    for (const GradeBoundary& boundary : scheme){
        if (mark >= boundary.getMinimumMark()){
            grade = boundary.getGrade();
            gpa = boundary.getGPA();
            remarks = boundary.getRemarks();
            return;
        }
    }
}
