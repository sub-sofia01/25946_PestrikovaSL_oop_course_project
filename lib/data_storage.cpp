#include "data_storage.h"
#include "student.h"
#include "teacher.h"
#include "subject.h"
#include "group.h"
#include "my_exception.h"

#include <algorithm>

// Студенты
void DataStorage::addStudent(std::unique_ptr<Student> student) {
    if (!student) {
        throw MyException("Нельзя добавить пустого студента");
    }
    if (findStudentById(student->getId()) != nullptr) {
        throw MyException("Студент с таким ID уже существует");
    }
    
    students.push_back(std::move(student));
}
Student* DataStorage::findStudentById(unsigned int id) const {
    for (const auto& student : students) {
        if (student->getId() == id) {
            return student.get();
        }
    }
    return nullptr;
}
std::vector<Student*> DataStorage::findStudentsByGroup(const std::string& groupNumber) const {
    std::vector<Student*> result;
    for (const auto& student : students) {
        if (student->getGroupNumber() == groupNumber) {
            result.push_back(student.get());
        }
    }
    return result;
}
void DataStorage::removeStudent(unsigned int id) {
    auto it = std::find_if(students.begin(), students.end(), [id](const std::unique_ptr<Student>& s) {
            return s->getId() == id;
        });
    
    if (it != students.end()) {
        students.erase(it);
    }
}
const std::vector<std::unique_ptr<Student>>& DataStorage::getAllStudents() const {
    return students;
}

// Преподаватели
void DataStorage::addTeacher(std::unique_ptr<Teacher> teacher) {
    if (!teacher) {
        throw MyException("Нельзя добавить пустого преподавателя");
    }
    if (findTeacherById(teacher->getId()) != nullptr) {
        throw MyException("Преподаватель с таким ID уже существует");
    }
    
    teachers.push_back(std::move(teacher));
}

Teacher* DataStorage::findTeacherById(unsigned int id) const {
    for (const auto& teacher : teachers) {
        if (teacher->getId() == id) {
            return teacher.get();
        }
    }
    return nullptr;
}

void DataStorage::removeTeacher(unsigned int id) {
    auto it = std::find_if(teachers.begin(), teachers.end(), [id](const std::unique_ptr<Teacher>& t) {
            return t->getId() == id;
        });
    
    if (it != teachers.end()) {
        teachers.erase(it);
    }
}
const std::vector<std::unique_ptr<Teacher>>& DataStorage::getAllTeachers() const {
    return teachers;
}

// Предметы
void DataStorage::addSubject(std::unique_ptr<Subject> subject) {
    if (!subject) {
        throw MyException("Нельзя добавить пустой предмет");
    }
    if (findSubjectById(subject->getId()) != nullptr) {
        throw MyException("Предмет с таким ID уже существует");
    }
    
    subjects.push_back(std::move(subject));
}
Subject* DataStorage::findSubjectById(unsigned int id) const {
    for (const auto& subject : subjects) {
        if (subject->getId() == id) {
            return subject.get();
        }
    }
    return nullptr;
}
void DataStorage::removeSubject(unsigned int id) {
    auto it = std::find_if(subjects.begin(), subjects.end(), [id](const std::unique_ptr<Subject>& s) {
            return s->getId() == id;
        });
    
    if (it != subjects.end()) {
        subjects.erase(it);
    }
}
const std::vector<std::unique_ptr<Subject>>& DataStorage::getAllSubjects() const {
    return subjects;
}

// Группы
void DataStorage::addGroup(std::unique_ptr<Group> group) {
    if (!group) {
        throw MyException("Нельзя добавить пустую группу");
    }
    if (findGroupByNumber(group->getNumber()) != nullptr) {
        throw MyException("Группа с таким номером уже существует");
    }
    
    groups.push_back(std::move(group));
}
Group* DataStorage::findGroupByNumber(const std::string& number) const {
    for (const auto& group : groups) {
        if (group->getNumber() == number) {
            return group.get();
        }
    }
    return nullptr;
}
void DataStorage::removeGroup(const std::string& number) {
    auto it = std::find_if(groups.begin(), groups.end(),
        [&number](const std::unique_ptr<Group>& g) {
            return g->getNumber() == number;
        });
    
    if (it != groups.end()) {
        groups.erase(it);
    }
}
const std::vector<std::unique_ptr<Group>>& DataStorage::getAllGroups() const {
    return groups;
}

// Очистка
void DataStorage::clear() {
    students.clear();
    teachers.clear();
    subjects.clear();
    groups.clear();
}