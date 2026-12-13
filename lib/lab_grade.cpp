#include "lab_grade.h"
#include "my_exception.h"
#include <iostream>
#include <sstream>
#include <iomanip>

LabGrade::LabGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
            const std::string& comment, unsigned int labNumber, double value, bool passed)
            : Grade(studentId, subjectId, date, comment), labNumber(labNumber), passed(passed) {
                setNumericValue(value);
            }

double LabGrade::getValue() const {
    return value;
}

double LabGrade::getNumericValue() const {
    return value / 2.0; 
}
bool LabGrade::isPassed() const {
    return passed;
}
GradeType LabGrade::getType() const {
    return GradeType::LAB;
}
unsigned int LabGrade::getLabNumber() const {
    return labNumber;
}

void LabGrade::setNumericValue(double value) {
    if(value < 0.0 || value > 10.0) {
        throw MyException("Оценка должна быть в диапазоне от 0 до 10");
    }

    this->value = value;
}
void LabGrade::setPassed(bool passed) {
    this->passed = passed;
}
void LabGrade::setLabNumber(unsigned int labNumber) {
    this->labNumber = labNumber;
}