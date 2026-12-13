#include "teacher.h"
#include <iostream>
#include <string>
#include <algorithm>

Teacher::Teacher() : Person(), department(""), academicDegree(""), academicTitle("") {}
Teacher::Teacher(const std::string& firstName, const std::string& lastName, const std::string& middleName,
        const std::string& phoneNumber, const std::string& email, const std::string& department,
        const std::string& academicDegree, const std::string& academicTitle)
        : Person(firstName, lastName, middleName, phoneNumber, email) {
            setDepartment(department);
            setAcademicDegree(academicDegree);
            setAcademicTitle(academicTitle);
        }

const std::string& Teacher::getDepartment() const {
    return department;
}
const std::string& Teacher::getAcademicDegree() const {
    return academicDegree;
}
const std::string& Teacher::getAcademicTitle() const {
    return academicTitle;
}
const std::vector<Subject*>& Teacher::getSubjects() const {
    return subjects;
}

void Teacher::setDepartment(const std::string& department) {
    if(department.empty()) {
        throw MyException("Кафедра не может быть пустой");
    }
    this->department = department;
}
void Teacher::setAcademicDegree(const std::string& academicDegree) {
    if(academicDegree.empty()) {
        throw MyException("Учёная степень не может быть пустой");
    }
    this->academicDegree = academicDegree;
}
void Teacher::setAcademicTitle(const std::string& academicTitle) {
    if(academicTitle.empty()) {
        throw MyException("Учёное звание не может быть пустой");
    }
    this->academicTitle = academicTitle;
}

// Работа со списком предметов
void Teacher::addSubject(Subject* subject) {
    if(subject == nullptr) {
        throw MyException("Нельзя добавить пустой предмет");
    }
    if (hasSubject(subject)) {
        throw MyException("Предмет уже добавлен");
    }

    subjects.push_back(subject);
}
void Teacher::removeSubject(Subject* subject) {
    std::vector<Subject*>::iterator it = std::find(subjects.begin(), subjects.end(), subject);
    if (it != subjects.end()) {
        subjects.erase(it);
    }
}
bool Teacher::hasSubject(Subject* subject) const {
    return std::find(subjects.begin(), subjects.end(), subject) != subjects.end();
}
size_t Teacher::getSubjectsCount() const {
    return subjects.size();
}