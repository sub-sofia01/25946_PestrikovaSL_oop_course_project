#pragma once
#include <string>
#include <ctime>
#include "enums.h"

/**
 * \file grade.h
 * \brief Declaration of the abstract base Grade class
 * 
 * Contains the definition of the base class for representing a student's 
 * grade for a specific subject in the electronic gradebook.
 */

/**
 * \class Grade
 * \brief Abstract base class representing a grade
 * 
 * It is the parent class for all specific grade types.
 * Stores common attributes: student ID, subject ID, date, and comment.
 * Contains pure virtual functions that must be implemented in derived classes
 */
class Grade {
protected:
    unsigned int studentId; ///< Unique student ID
    unsigned int subjectId; ///< Unique subject ID
    std::time_t date; ///< Date and time the grade was given
    std::string comment; ///< Comment for the grade

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date of the grade
     * \param comment Comment for the grade
     */
    Grade(unsigned int studentId, unsigned int subjectId, std::time_t date, const std::string& comment);

    /**
     * \brief Virtual default destructor
     * 
     * Ensures correct cleanup when deleting derived class objects using a base class pointer.
     */
    virtual ~Grade() = default;

    /**
     * \brief Gets the student ID
     * \return Student ID
     */
    unsigned int getStudentId() const;

    /**
     * \brief Gets the subject ID
     * \return Subject ID
     */
    unsigned int getSubjectId() const;

    /**
     * \brief Gets the date the grade was given
     * \return Date in Unix timestamp format
     */
    std::time_t getDate() const;

    /**
     * \brief Gets the date in a readable format
     * 
     * Converts the internal date representation to a "DD.MM.YYYY HH:MM:SS" string.
     * \return Formatted date string
     */
    std::string getDisplayTime() const;

    /**
     * \brief Gets the grade comment
     * \return Constant reference to the comment string
     */
    const std::string& getComment() const;

    /**
     * \brief Sets the student ID
     * \param studentId New student ID
     */
    void setStudentId(unsigned int studentId);

    /**
     * \brief Sets the subject ID
     * \param subjectId New subject ID
     */
    void setsubjectId(unsigned int subjectId);

    /**
     * \brief Sets the date the grade was given
     * \param date New date
     */
    void setDate(std::time_t date);

    /**
     * \brief Sets the grade comment
     * \param comment New comment
     */
    void setComment(const std::string& comment);

    /**
     * \brief Gets the numeric value of the grade
     * 
     * Pure virtual function, must be implemented in derived classes.
     * \return Numeric value of the grade
     */
    virtual double getNumericValue() const = 0;

    /**
     * \brief Checks if the grade is passed (pass/fail)
     * 
     * Pure virtual function, must be implemented in derived classes.
     * \return true if the grade is considered passed, false else
     */
    virtual bool isPassed() const = 0;

    /**
     * \brief Gets the grade type
     * 
     * Pure virtual function, must be implemented in derived classes.
     * \return Value from the GradeType enum
     */
    virtual GradeType getType() const = 0;
};