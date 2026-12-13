#pragma once
#include "person.h"
#include "subject.h"
#include <vector>

/**
 * \file teacher.h
 * \brief Declaration of the Teacher class
 * 
 * Contains the definition of the teacher class inheriting from the base Person class
 * with methods for managing a list of subjects.
 */

/**
 * \class Teacher
 * \brief Class representing a teacher
 * 
 * Inherits attributes from the Person class and adds information about 
 * academic degree, title, department, and stores a list of pointers to subjects
 */
class Teacher : public Person {
    std::string department; ///< Department name
    std::string academicDegree; ///< Academic degree
    std::string academicTitle; ///< Academic title
    std::vector<Subject*> subjects; ///< List of pointers to subjects

    public:
    /**
     * \brief Default constructor
     */
    Teacher();

    /**
     * \brief Parameterized constructor
     * 
     * \param firstName First name
     * \param lastName Last name
     * \param middleName Middle name
     * \param phoneNumber Phone number
     * \param email Email address
     * \param department Department name
     * \param academicDegree Academic degree
     * \param academicTitle Academic title
     */
    Teacher(const std::string& firstName, const std::string& lastName, const std::string& middleName,
            const std::string& phoneNumber, const std::string& email, const std::string& department,
            const std::string& academicDegree, const std::string& academicTitle);

    /**
     * \brief Default destructor
     */
    ~Teacher() override = default;

    /**
     * \brief Gets the department name
     * \return Reference to the department string
     */
    const std::string& getDepartment() const;

    /**
     * \brief Gets the academic degree
     * \return Reference to the academic degree string
     */
    const std::string& getAcademicDegree() const;

    /**
     * \brief Gets the academic title
     * \return Reference to the academic title string
     */
    const std::string& getAcademicTitle() const;

    /**
     * \brief Gets the list of subjects
     * \return Constant reference to the vector of Subject pointers
     */
    const std::vector<Subject*>& getSubjects() const;

    /**
     * \brief Sets the department name
     * \param department New department name
     * \throws MyException If the string is empty
     */
    void setDepartment(const std::string& department);

    /**
     * \brief Sets the academic degree
     * \param academicDegree New academic degree
     * \throws MyException If the string is empty
     */
    void setAcademicDegree(const std::string& academicDegree);

    /**
     * \brief Sets the academic title
     * \param academicTitle New academic title
     * \throws MyException If the string is empty
     */
    void setAcademicTitle(const std::string& academicTitle);

    // Subject list management
    
    /**
     * \brief Adds a subject to the list of subjects
     * 
     * \param subject Pointer to the Subject object to add
     * \throws MyException If the subject pointer is nullptr or the subject is already in the list
     */
    void addSubject(Subject* subject);

    /**
     * \brief Removes a subject from the list of subjects
     * 
     * If the subject is not found, the method completes without errors.
     * \param subject Pointer to the Subject object to remove
     */
    void removeSubject(Subject* subject);

    /**
     * \brief Checks if a subject is in the list
     * 
     * \param subject Pointer to the Subject object to check
     * \return true if the subject is in the list, false else
     */
    bool hasSubject(Subject* subject) const;

    /**
     * \brief Gets the number of taught subjects
     * \return Current number of elements in the subjects vector
     */
    size_t getSubjectsCount() const;
};