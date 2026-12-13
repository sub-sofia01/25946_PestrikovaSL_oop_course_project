#pragma once
#include <string>
#include "grade.h"

/**
 * \file coursework_grade.h
 * \brief Declaration of the CourseworkGrade class
 * 
 * Contains the definition of the coursework grade class, 
 * which inherits from the base Grade class.
 */

/**
 * \class CourseworkGrade
 * \brief Class representing a coursework grade
 * 
 * Inherits from Grade and adds specific attributes for coursework:
 * the topic, numeric value, and pass/fail status.
 */
class CourseworkGrade : public Grade {
private:
    std::string topic; ///< Coursework topic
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
     * \param topic Coursework topic
     * \param value Numeric grade value
     * \param passed Pass/fail status
     */
    CourseworkGrade(unsigned int studentId, unsigned int subjectId, std::time_t date,
              const std::string& comment, const std::string& topic, double value, bool passed);
    
    /**
     * \brief Default destructor
     */
    ~CourseworkGrade() override = default;

    /**
     * \brief Gets the numeric grade value
     * \return Current grade value
     */
    double getValue() const;
    
    /**
     * \brief Gets the numeric value of the grade
     * 
     * Returns the value if passed, otherwise returns 2.0.
     * \return Numeric value of the grade
     */
    double getNumericValue() const override;

    /**
     * \brief Checks if the coursework is passed
     * \return true if passed, false otherwise
     */
    bool isPassed() const override;

    /**
     * \brief Gets the grade type
     * \return GradeType::COURSEWORK
     */
    GradeType getType() const override;

    /**
     * \brief Gets the coursework topic
     * \return Constant reference to the topic string
     */
    const std::string& getTopic() const;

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

    /**
     * \brief Sets the coursework topic
     * \param topic New topic
     * \throws MyException if the string is empty
     */
    void setTopic(const std::string& topic);
};