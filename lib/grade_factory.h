#pragma once

#include <memory>
#include <string>
#include <ctime>
#include "enums.h"

class Grade;

/**
 * \file grade_factory.h
 * \brief Declaration of the GradeFactory class
 * 
 * Contains the definition of the factory class for creating different types of grade objects.
 */

/**
 * \class GradeFactory
 * \brief Factory class for creating Grade objects
 * 
 * Implements the Factory design pattern to create specific grade objects 
 * (ExamGrade, TestGrade, LabGrade, CourseworkGrade) based on the GradeType.
 * Uses std::unique_ptr for automatic memory management of created objects.
 */
class GradeFactory {
public:
    /**
     * \brief Creates a grade object of the specified type
     * 
     * Depending on the GradeType, creates and returns a smart pointer to the grade class.
     * Not all parameters are used for every grade type.
     * 
     * \param type Type of the grade to create
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date of the grade
     * \param comment Comment for the grade
     * \param value Numeric grade value
     * \param passed Pass/fail status
     * \param labNumber Lab work number (used only for LAB type)
     * \param topic Coursework topic (used only for COURSEWORK type)
     * \return Smart pointer to the created Grade object
     * \throws MyException If the grade type is unknown
     */
    static std::unique_ptr<Grade> createGrade(GradeType type, unsigned int studentId,
        unsigned int subjectId, std::time_t date, const std::string& comment, double value,
        bool passed, unsigned int labNumber, const std::string& topic);
};