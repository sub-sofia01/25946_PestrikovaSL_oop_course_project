#include "group.h"
#include "my_exception.h"
#include "student.h"
#include <algorithm>

Group::Group() : number(""), faculty(""), semNumber(0) {}
Group::Group(const std::string& number, const std::string& facult, unsigned int semNumber) {
    setNumber(number);
    setFaculty(facult);
    setSemNumber(semNumber);
}

const std::string& Group::getNumber() const {
    return number;
}
const std::vector<Student*>& Group::getStudents() const {
    return students;
}
const std::string& Group::getFaculty() const {
    return faculty;
}
unsigned int Group::getSemNumber() const {
    return semNumber;
}
size_t Group::getSize() const {
    return students.size();
}

void Group::setNumber(const std::string& number) {
    if (number.empty()) {
        throw MyException("Номер группы не может быть пустым");
    }

    this->number = number;
}
void Group::setFaculty(const std::string& faculty) {
    if (faculty.empty()) {
        throw MyException("Факультет не может быть пустым");
    }
    this->faculty = faculty;
}
void Group::setSemNumber(unsigned int semNumber) {
    if (semNumber == 0) {
        throw MyException("Номер семестра должен быть больше нуля");
    }
    if (semNumber > 10) {
        throw MyException("Номер семестра не может быть больше десяти");
    }
    this->semNumber = semNumber;
}

void Group::addStudent(Student* student) {
    if (student == nullptr) {
        throw MyException("Нельзя добавить пустого студента");
    }
    if (hasStudent(student)) {
        throw MyException("Студент уже состоит в этой группе");
    }
    
    students.push_back(student);
}
void Group::removeStudent(Student* student) {
    std::vector<Student*>::iterator it = std::find(students.begin(), students.end(), student);

    if (it != students.end()) {
        students.erase(it);
    }
}
bool Group::hasStudent(Student* student) const {
    return std::find(students.begin(), students.end(), student) != students.end();
}