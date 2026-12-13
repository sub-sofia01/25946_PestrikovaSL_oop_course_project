#include "grade.h"
#include "my_exception.h"
#include <iostream>


Grade::Grade(unsigned int studentId, unsigned int subjectId, std::time_t date, const std::string& comment)
        : studentId(studentId), subjectId(subjectId), date(date), comment(comment) {}

unsigned int Grade::getStudentId() const {
    return studentId;
}
unsigned int Grade::getSubjectId() const {
    return subjectId;
}
std::time_t Grade::getDate() const {
    return date;
}

std::string Grade::getDisplayTime() const {
    std::tm* local_tm = std::localtime(&date);
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", local_tm);

    return buffer;
}

const std::string& Grade::getComment() const {
    return comment;
}

void Grade::setStudentId(unsigned int studentId) {
    this->studentId = studentId;
}
void Grade::setsubjectId(unsigned int subjectId) {
    this->subjectId = subjectId;
}
void Grade::setDate(std::time_t date) {
    this->date = date;
}
void Grade::setComment(const std::string& comment) {
    this->comment = comment;
}