#include "student.h"
#include <iostream>

Student::Student() : Person(), groupNumber("") {}

Student::Student(const std::string& firstName, const std::string& lastName, const std::string& middleName,
                const std::string& phoneNumber, const std::string& email, const std::string& groupNumber)
                : Person(firstName, lastName, middleName, phoneNumber, email) {
    setGroupNumber(groupNumber);
}

const std::string& Student::getGroupNumber() const {
    return groupNumber;
}

void Student::setGroupNumber(const std::string& groupNumber) {
    if (groupNumber.empty()) {
        throw MyException("Номер группы не может быть пустым");
    }
    this->groupNumber = groupNumber;
}