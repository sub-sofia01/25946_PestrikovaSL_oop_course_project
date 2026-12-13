#pragma once
#include "person.h"

/**
 * \file student.h
 * \brief Declaration of the Student class
 * 
 * Contains the definition of the Student class, which inherits from the base Person class.
 */

/**
 * \class Student
 * \brief Class representing a student
 * 
 * Inherits all attributes from the Person class and adds group number
 */
class Student : public Person {
    std::string groupNumber; ///< Study group number the student is assigned to

    public:

    /**
     * \brief Default constructor
     * 
     * Initializes the base Person class and sets the group number to an empty string.
     */
    Student();

    /**
     * \brief Parameterized constructor
     * 
     * \param firstName First name
     * \param lastName Last name
     * \param middleName Middle name
     * \param phoneNumber Phone number
     * \param email Email address
     * \param groupNumber Study group number
     */
    Student(const std::string& firstName, const std::string& lastName, const std::string& middleName,
            const std::string& phoneNumber, const std::string& email, const std::string& groupNumber);
            
    /**
     * \brief Default destructor
     */
    ~Student() override = default;

    /**
     * \brief Gets the study group number
     * \return Reference to the group number string
     */
    const std::string& getGroupNumber() const;

    /**
     * \brief Sets the study group number
     * \param groupNumber New group number
     * \throws MyException if the string is empty
     */
    void setGroupNumber(const std::string& groupNumber);
};