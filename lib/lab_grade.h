#pragma once
#include <string>
#include "grade.h"

/**
 * \file lab_grade.h
 * \brief Declaration of the LabGrade class
 * 
 * Contains the definition of the lab grade class, which inherits from the base Grade class.
 */

/**
 * \class LabGrade
 * \brief Class representing a lab grade
 * 
 * Inherits from Grade and adds the lab number, numeric value, and pass/fail status.
 */
class LabGrade : public Grade {
private:
    unsigned int labNumber; ///< Lab work number
    double value; ///< Numeric grade value (from 0 to 10)
    bool passed; ///< Pass/fail status

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date of the grade
     * \param comment Comment for the grade
     * \param labNumber Lab work number
     * \param value Numeric grade value
     * \param passed Pass/fail status
     */
    LabGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
              const std::string& comment, unsigned int labNumber, double value, bool passed);
              
    /**
     * \brief Default destructor
     */
    ~LabGrade() override = default;

    /**
     * \brief Gets the numeric grade value
     * \return Current grade value
     */
    double getValue() const;

    /**
     * \brief Gets the numeric value of the grade
     * 
     * Returns the value divided by 2.0 (to convert from 0-10 to 0-5).
     * \return Numeric value of the grade
     */
    double getNumericValue() const override;

    /**
     * \brief Checks if the lab is passed
     * \return true if passed, false else
     */
    bool isPassed() const override;

    /**
     * \brief Gets the grade type
     * \return GradeType::LAB
     */
    GradeType getType() const override;

    /**
     * \brief Gets the lab work number
     * \return Lab work number
     */
    unsigned int getLabNumber() const;

    /**
     * \brief Sets the numeric grade value
     * \param value New grade value
     * \throws MyException if the value is less than 0.0 or greater than 10.0
     */
    void setNumericValue(double value);

    /**
     * \brief Sets the pass/fail status
     * \param passed New pass/fail status
     */
    void setPassed(bool passed);

    /**
     * \brief Sets the lab work number
     * \param labNumber New lab work number
     */
    void setLabNumber(unsigned int labNumber);
};