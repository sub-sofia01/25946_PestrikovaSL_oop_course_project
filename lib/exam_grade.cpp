#include "exam_grade.h"
#include "my_exception.h"
#include <iostream>
#include <sstream>
#include <iomanip>

ExamGrade::ExamGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
            const std::string& comment, double value, bool passed)
            : Grade(studentId, subjectId, date, comment), passed(passed) {
                setNumericValue(value);
            }

double ExamGrade::getValue() const {
    return value;
}
double ExamGrade::getNumericValue() const {
    return value;
}
bool ExamGrade::isPassed() const {
    return passed;
}
GradeType ExamGrade::getType() const {
    return GradeType::EXAM;
}
void ExamGrade::setNumericValue(double value) {
    if (value < 2.0 || value > 5.0) {
        throw MyException("Оценка должна быть в диапазоне от 2 до 5");
    }

    this->value = value;
}
void ExamGrade::setPassed(bool passed) {
    this->passed = passed;
}