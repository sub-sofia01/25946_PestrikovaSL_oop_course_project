#include "person.h"
#include <iostream>

unsigned int Person::nextId = 1;

Person::Person() : id(0), firstName(""), lastName(""), middleName(""), phoneNumber(""), email("") {}

Person::Person(const std::string& firstName, const std::string& lastName, const std::string& middleName,
                const std::string& phoneNumber, const std::string& email) {
    setFirstName(firstName);
    setLastName(lastName);
    setMiddleName(middleName);
    setPhoneNumber(phoneNumber);
    setEmail(email);
    id = nextId++;
}

unsigned int Person::getId() const {
    return id;
}
const std::string& Person::getFirstName() const {
    return firstName;
}
const std::string& Person::getLastName() const {
    return lastName;
}
const std::string& Person::getMiddleName() const {
    return middleName;
}
const std::string& Person::getPhoneNumber() const {
    return phoneNumber;
}
const std::string& Person::getEmail() const {
    return email;
}
std::string Person::getFullName() const {
    std::string fullName = firstName + " " + lastName;
    if (!middleName.empty())
        fullName += " " + middleName;

    return fullName;
}

void Person::setId(unsigned int id) {
    if (id == 0) {
        throw MyException("ID не может быть равен нулю");
    }
    this->id = id;
    
    if (id >= nextId) {
        nextId = id + 1;
    }
}
void Person::setFirstName(const std::string& firstName) {
    if (firstName.empty()) {
        throw MyException("Имя не может быть пустым");
    }

    this->firstName = firstName;
}
void Person::setLastName(const std::string& lastName) {
    if (lastName.empty()) {
        throw MyException("Фамилия не может быть пустой");
    }

    this->lastName = lastName;
}
void Person::setMiddleName(const std::string& middleName) {
    this->middleName = middleName;
}
void Person::setPhoneNumber(const std::string& phoneNumber) {
    if (phoneNumber.empty()) {
        throw MyException("Номер телефона обязательно указать");
    }
    if (phoneNumber.size() < 7 || phoneNumber.size() > 20) {
        throw MyException("Некорректный номер телефона: длина должна быть от 7 до 20 символов");
    }
    for (char c : phoneNumber) {
        if (!std::isdigit(c) && c != '+' && c != '-' && c != ' ' && c != '(' && c != ')') {
            throw MyException("Некорректный номер телефона: разрешены только цифры, +, -, пробелы и скобки");
        }
    }
    if (phoneNumber.find('+') != std::string::npos && phoneNumber.find('+') != 0) {
        throw MyException("Некорректный номер телефона: + может быть только в начале");
    }

    this->phoneNumber = phoneNumber;
}
void Person::setEmail(const std::string& email) {
    if (email.empty()) {
        throw MyException("Почту обязательно указать");
    }
    if (email.find('@') == std::string::npos) {
        throw MyException("Некорректный email: отсутствует @");
    }
    if (email.find('.') == std::string::npos) {
        throw MyException("Некорректный email: отсутствует .");
    }
    if (email.find('@') == 0 || email.find('@') == email.size() - 1) {
        throw MyException("Некорректный email: @ не может быть в начале или конце");
    }
    if (email.find('.') == 0 || email.find('.') == email.size() - 1) {
        throw MyException("Некорректный email: . не может быть в начале или конце");
    }
    if (email.find('.') - email.find('@') <= 1) {
        throw MyException("Некорректный email: между @ и . должен быть хотя бы один символ");
    }
    
    this->email = email;
}