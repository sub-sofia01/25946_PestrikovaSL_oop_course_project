#pragma once

#include <vector>
#include <memory>
#include <ctime>

class DataStorage;
class Grade;
class Student;
class Subject;

/**
 * \file grade_service.h
 * \brief Declaration of the GradeService class
 * 
 * Contains the definition of the service class for managing grades 
 * in the electronic gradebook.
 */

/**
 * \class GradeService
 * \brief Service class for managing student grades
 * 
 * Provides business logic for adding, removing, and analyzing grades.
 * Uses a DataStorage object to access students and subjects.
 * Performs validation of student and subject ID before operations.
 */
class GradeService {
private:
    DataStorage* storage; ///< Pointer to the data storage

    /**
     * \brief Validates that a student with the given ID exists
     * 
     * \param studentId Student ID to validate
     * \return Pointer to the found Student object
     * \throws MyException if the student is not found
     */
    Student* validateStudent(unsigned int studentId) const;

    /**
     * \brief Validates that a subject with the given ID exists
     * 
     * \param subjectId Subject ID to validate
     * \return Pointer to the found Subject object
     * \throws MyException if the subject is not found
     */
    Subject* validateSubject(unsigned int subjectId) const;

    /**
     * \brief Checks if a grade for the given student, subject, and date already exists
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param date Date to check
     * \return true if a duplicate exists, false otherwise
     */
    bool hasDuplicateGrade(unsigned int studentId, unsigned int subjectId, std::time_t date) const;

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param storage Pointer to the DataStorage object
     * \throws MyException if the storage pointer is nullptr
     */
    GradeService(DataStorage* storage);

    /**
     * \brief Default destructor
     */
    ~GradeService() = default;

    /**
     * \brief Adds a grade for a student in a subject
     * 
     * Performs multiple validations: checks that the grade is not null, 
     * that student and subject IDs match, and that no duplicate grade exists for the same date.
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param grade Smart pointer to the grade to add
     * \throws MyException if the grade is null, IDs do not match, or a duplicate exists
     */
    void addGrade(unsigned int studentId, unsigned int subjectId, std::unique_ptr<Grade> grade);

    /**
     * \brief Removes a grade by index from the subject's grade list
     * 
     * \param subjectId Subject ID
     * \param gradeIndex Index of the grade to remove
     * \throws MyException if the subject is not found or the index is out of bounds
     */
    void removeGrade(unsigned int subjectId, size_t gradeIndex);

    /**
     * \brief Gets all grades for a specific student in a specific subject
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \return Vector of pointers to Grade objects
     * \throws MyException if the student or subject is not found
     */
    std::vector<Grade*> getStudentGrades(unsigned int studentId, unsigned int subjectId) const;

    /**
     * \brief Calculates the average grade for a student in a specific subject
     * 
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \return Average numeric value of grades, or 0.0 if no grades exist
     * \throws MyException if the student or subject is not found
     */
    double calculateStudentAverage(unsigned int studentId, unsigned int subjectId) const;

    /**
     * \brief Calculates the overall GPA (Grade Point Average) for a student across all subjects
     * 
     * Computes the average per subject first, then averages those subject averages.
     * 
     * \param studentId Student ID
     * \return Overall GPA, or 0.0 if the student has no grades
     * \throws MyException if the student is not found
     */
    double calculateStudentGPA(unsigned int studentId) const;
};