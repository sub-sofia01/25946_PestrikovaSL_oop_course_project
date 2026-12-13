#pragma once
#include <string>
#include "grade.h"

/**
 * \file test_grade.h
 * \brief Declaration of the TestGrade class
 * 
 * Contains the definition of the test grade class, 
 * which inherits from the base Grade class.
 */

/**
 * \class TestGrade
 * \brief Class representing a test grade
 * 
 * Inherits from Grade and represents a pass/fail test. 
 * The numeric value is automatically determined by the pass status: 
 * 5.0 if passed, 2.0 if failed.
 */
class TestGrade : public Grade {
private:
    bool passed; ///< Pass/fail status

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date of the grade
     * \param comment Comment for the grade
     * \param passed Pass/fail status
     */
    TestGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
              const std::string& comment, bool passed);
              
    /**
     * \brief Default destructor
     */
    ~TestGrade() override = default;

    /**
     * \brief Gets the numeric value of the grade
     * 
     * Returns 5.0 if passed, otherwise returns 2.0.
     * \return Numeric value of the grade
     */
    double getNumericValue() const override;

    /**
     * \brief Checks if the test is passed
     * \return true if passed, false otherwise
     */
    bool isPassed() const override;

    /**
     * \brief Gets the grade type
     * \return GradeType::TEST
     */
    GradeType getType() const override;

    /**
     * \brief Sets the pass/fail status
     * \param passed New pass/fail status
     */
    void setPassed(bool passed);
};