#include "coursework_grade.h"
#include "my_exception.h"
#include <iostream>
#include <sstream>
#include <iomanip>

CourseworkGrade::CourseworkGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
            const std::string& comment, const std::string& topic, double value, bool passed)
            : Grade(studentId, subjectId, date, comment), passed(passed) {
                setTopic(topic);
                setNumericValue(value);
            }

double CourseworkGrade::getValue() const {
    return value;
}

double CourseworkGrade::getNumericValue() const {
    return passed ? value : 2.0;
}
bool CourseworkGrade::isPassed() const {
    return passed;
}
GradeType CourseworkGrade::getType() const {
    return GradeType::COURSEWORK;
}
const std::string& CourseworkGrade::getTopic() const {
    return topic;
}

void CourseworkGrade::setNumericValue(double value) {
    if (value < 2.0 || value > 5.0)
    {
        throw MyException("Оценка должна быть в диапазоне от 2 до 5");
    }
    
    this->value = value;
}
void CourseworkGrade::setPassed(bool passed) {
    this->passed = passed;
}
void CourseworkGrade::setTopic(const std::string& topic) {
    if (topic.empty()) {
        throw MyException("Тема курсовой работы не может быть пустой");
    }

    this->topic = topic;
}