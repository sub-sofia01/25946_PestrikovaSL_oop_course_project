#pragma once
#include <string>
#include "grade.h"

/**
 * \file exam_grade.h
 * \brief Declaration of the ExamGrade class
 * 
 * Contains the definition of the exam grade class, which inherits from the base Grade class.
 */

/**
 * \class ExamGrade
 * \brief Class representing an exam grade
 * 
 * Inherits from Grade and adds numeric value and a pass/fail status.
 */
class ExamGrade : public Grade {
    double value; ///< Numeric grade value
    bool passed; ///< Pass/fail status

    public:
    /**
     * \brief Parameterized constructor
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date of the grade
     * \param comment Comment for the grade
     * \param value Numeric grade value
     * \param passed Pass/fail status
     */
    ExamGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
              const std::string& comment, double value, bool passed);
              
    /**
     * \brief Default destructor
     */
    ~ExamGrade() override = default;

    /**
     * \brief Gets the numeric grade value
     * \return Current grade value
     */
    double getValue() const;

    /**
     * \brief Gets the numeric value of the grade
     * \return Numeric value of the grade
     */
    double getNumericValue() const override;

    /**
     * \brief Checks if the exam is passed
     * \return true if passed, false else
     */
    bool isPassed() const override;

    /**
     * \brief Gets the grade type
     * \return GradeType::EXAM
     */
    GradeType getType() const override;

    /**
     * \brief Sets the numeric grade value
     * \param value New grade value
     * \throws MyException if the value is less than 2.0 or greater than 5.0
     */
    void setNumericValue(double value);

    /**
     * \brief Sets the pass/fail status
     * \param passed New pass/fail status
     */
    void setPassed(bool passed);
};