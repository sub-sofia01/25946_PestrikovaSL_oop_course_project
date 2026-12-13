#pragma once

#include <vector>
#include <memory>
#include <string>
#include "student.h"
#include "teacher.h"
#include "subject.h"
#include "group.h"

/**
 * \file data_storage.h
 * \brief Declaration of the DataStorage class
 * 
 * Contains the definition of the central in-memory storage for 
 * all entities in the electronic gradebook.
 */

/**
 * \class DataStorage
 * \brief Central in-memory storage for gradebook entities
 * 
 * Manages the lifecycle of students, teachers, subjects, and groups using std::unique_ptr.
 * Provides methods to add, find, remove and retrieve all entities of each type.
 */
class DataStorage {
private:
    std::vector<std::unique_ptr<Student>> students; ///< List of all students
    std::vector<std::unique_ptr<Teacher>> teachers; ///< List of all teachers
    std::vector<std::unique_ptr<Subject>> subjects; ///< List of all subjects
    std::vector<std::unique_ptr<Group>> groups; ///< List of all groups

public:
    /**
     * \brief Default constructor
     */
    DataStorage() = default;

    /**
     * \brief Default destructor
     */
    ~DataStorage() = default;

    // Students

    /**
     * \brief Adds a new student to the storage
     * \param student Smart pointer to the student
     * \throws MyException if the student pointer is nullptr or a student with this ID already exists
     */
    void addStudent(std::unique_ptr<Student> student);

    /**
     * \brief Finds a student by ID
     * \param id Student ID
     * \return Pointer to the student, or nullptr if not found
     */
    Student* findStudentById(unsigned int id) const;

    /**
     * \brief Finds all students in a specific group
     * \param groupNumber Group number
     * \return Vector of pointers to students in the group
     */
    std::vector<Student*> findStudentsByGroup(const std::string& groupNumber) const;

    /**
     * \brief Removes a student by ID
     * \note Does nothing if the student is not found
     * \param id Student ID
     */
    void removeStudent(unsigned int id);

    /**
     * \brief Gets all students
     * \return Constant reference to the vector of student smart pointers
     */
    const std::vector<std::unique_ptr<Student>>& getAllStudents() const;

    // Teachers

    /**
     * \brief Adds a new teacher to the storage
     * \param teacher Smart pointer to the teacher
     * \throws MyException if the teacher pointer is nullptr or a teacher with this ID already exists
     */
    void addTeacher(std::unique_ptr<Teacher> teacher);

    /**
     * \brief Finds a teacher by ID
     * \param id Teacher ID
     * \return Pointer to the teacher, or nullptr if not found
     */
    Teacher* findTeacherById(unsigned int id) const;

    /**
     * \brief Removes a teacher by ID
     * \note Does nothing if the teacher is not found
     * \param id Teacher ID
     */
    void removeTeacher(unsigned int id);

    /**
     * \brief Gets all teachers
     * \return Constant reference to the vector of teacher smart pointers
     */
    const std::vector<std::unique_ptr<Teacher>>& getAllTeachers() const;

    // Subjects

    /**
     * \brief Adds a new subject to the storage
     * \param subject Smart pointer to the subject
     * \throws MyException if the subject pointer is nullptr or a subject with this ID already exists
     */
    void addSubject(std::unique_ptr<Subject> subject);

    /**
     * \brief Finds a subject by ID
     * \param id Subject ID
     * \return Pointer to the subject, or nullptr if not found
     */
    Subject* findSubjectById(unsigned int id) const;

    /**
     * \brief Removes a subject by ID
     * \note Does nothing if the subject is not found
     * \param id Subject ID
     */
    void removeSubject(unsigned int id);

    /**
     * \brief Gets all subjects
     * \return Constant reference to the vector of subject smart pointers
     */
    const std::vector<std::unique_ptr<Subject>>& getAllSubjects() const;

    // Groups

    /**
     * \brief Adds a new group to the storage
     * \param group Smart pointer to the group
     * \throws MyException if the group pointer is nullptr or a group with this number already exists
     */
    void addGroup(std::unique_ptr<Group> group);

    /**
     * \brief Finds a group by its number
     * \param number Group number
     * \return Pointer to the group, or nullptr if not found
     */
    Group* findGroupByNumber(const std::string& number) const;

    /**
     * \brief Removes a group by its number
     * \note Does nothing if the group is not found
     * \param number Group number
     */
    void removeGroup(const std::string& number);

    /**
     * \brief Gets all groups
     * \return Constant reference to the vector of group smart pointers
     */
    const std::vector<std::unique_ptr<Group>>& getAllGroups() const;

    
    /**
     * \brief Clears all storage vectors
     * 
     * Removes all students, teachers, subjects, and groups, 
     * automatically freeing their memory.
     */
    void clear();
};