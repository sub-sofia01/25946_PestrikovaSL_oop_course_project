#include "test_grade.h"
#include <iostream>

TestGrade::TestGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
            const std::string& comment, bool passed)
            : Grade(studentId, subjectId, date, comment), passed(passed) {}

double TestGrade::getNumericValue() const {
    return passed ? 5.0 : 2.0;
}
bool TestGrade::isPassed() const {
    return passed;
}
GradeType TestGrade::getType() const {
    return GradeType::TEST;
}

void TestGrade::setPassed(bool passed) {
    this->passed = passed;
}