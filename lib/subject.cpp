#include "subject.h"
#include "my_exception.h"
#include "teacher.h"
#include <iostream>
#include <algorithm>

unsigned int Subject::nextId = 1;

Subject::Subject() : id(0), name(""), gradeType(GradeType::EXAM), hours(0), lector(nullptr) {}
Subject::Subject(const std::string& name, GradeType gradeType, unsigned int hours) : lector(nullptr) {
    setName(name);
    setGradeType(gradeType);
    setHours(hours);
    id = nextId++;
}

unsigned int Subject::getId() const {
    return id;
}
const std::string& Subject::getName() const {
    return name;
}
GradeType Subject::getGradeType() const {
    return gradeType;
}
unsigned int Subject::getHours() const {
    return hours;
}
Teacher* Subject::getLector() const {
    return lector;
}
const std::vector<std::unique_ptr<Grade>>& Subject::getGrades() const {
    return grades;
}

void Subject::setId(unsigned int id) {
    if (id == 0) {
        throw MyException("ID не может быть равен нулю");
    }
    this->id = id;
    
    if (id >= nextId) {
        nextId = id + 1;
    }
}
void Subject::setName(const std::string& name) {
    if (name.empty()) {
        throw MyException("Название предмета не может быть пустым");
    }

    this->name = name;
}
void Subject::setGradeType(GradeType gradeType) {
    this->gradeType = gradeType;
}
void Subject::setHours(unsigned int hours) {
    if (hours == 0) {
        throw MyException("Колчество часов должно быть больше нуля");
    }

    this->hours = hours;
}
void Subject::setLector(Teacher* lector) {
    if (lector == nullptr) {
        throw MyException("Лектор не может быть пустым");
    }

    this->lector = lector;
}

// Работа с оценками
void Subject::addGrade(std::unique_ptr<Grade> grade) {
    if(grade == nullptr) {
        throw MyException("Нельзя добавить пустую оценку");
    }
    grades.push_back(std::move(grade));
}
void Subject::removeGrade(size_t index) {
    if (index >= grades.size()) {
        throw MyException("Индекс оценки вне диапазона");
    }
    grades.erase(grades.begin() + index);
}
std::vector<Grade*> Subject::getGradesForStudent(unsigned int studentId) const {
    std::vector<Grade*> result;

    for (const std::unique_ptr<Grade>& grade : grades) {
        if (grade->getStudentId() == studentId) {
            result.push_back(grade.get());
        }
    }
    
    return result;
}
size_t Subject::getGradesCount() const {
    return grades.size();
}