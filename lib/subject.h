#pragma once
#include <string>
#include <vector>
#include <memory>
#include "grade.h"
#include "enums.h"

class Teacher;

/**
 * \file subject.h
 * \brief Declaration of the Subject class
 * 
 * Contains the definition of the subject class, including information 
 * about the teacher, hours, grading system, and methods to manage student grades.
 */

/**
 * \class Subject
 * \brief Class representing a study subject in the electronic gradebook
 * 
 * Stores subject data: name, grading type, hours, and a pointer to the teacher. 
 * Owns the list of student grades using std::unique_ptr, which guarantees 
 * automatic memory cleanup when the subject is deleted.
 */
class Subject {
private:
    static unsigned int nextId; ///< Static counter for generating unique IDs (initialized to 1)

    unsigned int id; ///< Unique subject ID
    std::string name; ///< Subject name
    GradeType gradeType; ///< Grading system type (e.g., exam or pass/fail)
    unsigned int hours; ///< Number of academic hours
    Teacher* lector; ///< Pointer to the teacher conducting the subject (does not own the object)
    std::vector<std::unique_ptr<Grade>> grades; ///< List of grades managed using smart pointers

public:
    /**
     * \brief Default constructor
     * 
     * Initializes ID to 0, name to an empty string, grade type to "Exam", 
     * hours to 0, and lector to nullptr.
     */
    Subject();

    /**
     * \brief Parameterized constructor
     * 
     * Initializes fields using setters and assigns a unique ID from the static counter.
     * 
     * \param name Subject name
     * \param gradeType Grading system type
     * \param hours Number of hours
     * \throws MyException if the name is empty or hours is 0
     */
    Subject(const std::string& name, GradeType gradeType, unsigned int hours);

    /**
     * \brief Default destructor
     * 
     * Automatically frees the memory of all Grade objects 
     * stored in the unique_ptr vector.
     */
    ~Subject() = default;

    /**
     * \brief Gets the unique identifier
     * \return Subject ID
     */
    unsigned int getId() const;

    /**
     * \brief Gets the subject name
     * \return Constant reference to the name string
     */
    const std::string& getName() const;

    /**
     * \brief Gets the grading system type
     * \return Value from the GradeType enum
     */
    GradeType getGradeType() const;

    /**
     * \brief Gets the number of hours
     * \return Number of academic hours
     */
    unsigned int getHours() const;

    /**
     * \brief Gets the pointer to the teacher
     * \return Pointer to the Teacher object (or nullptr if not assigned)
     */
    Teacher* getLector() const;

    /**
     * \brief Gets the list of all grades for the subject
     * \return Constant reference to the vector of smart pointers to Grade
     */
    const std::vector<std::unique_ptr<Grade>>& getGrades() const;

    /**
     * \brief Sets the unique identifier
     * 
     * Also automatically updates the static nextId if the provided 
     * id is greater than or equal to the current nextId.
     * \param id New identifier
     * \throws MyException if id is equal to 0
     */
    void setId(unsigned int id);

    /**
     * \brief Sets the subject name
     * \param name New name
     * \throws MyException if the string is empty
     */
    void setName(const std::string& name);

    /**
     * \brief Sets the grading system type
     * \param gradeType New grading type
     */
    void setGradeType(GradeType gradeType);

    /**
     * \brief Sets the number of hours
     * \param hours New number of hours
     * \throws MyException if hours is 0
     */
    void setHours(unsigned int hours);

    /**
     * \brief Assigns a teacher to the subject
     * \param lector Pointer to the Teacher object
     * \throws MyException if the lector pointer is nullptr
     */
    void setLector(Teacher* lector);

    // Grade management

    /**
     * \brief Adds a grade to the list
     * 
     * Takes ownership of the grade object using std::move.
     * \param grade Smart pointer to the grade to add
     * \throws MyException if the grade pointer is nullptr
     */
    void addGrade(std::unique_ptr<Grade> grade);

    /**
     * \brief Removes a grade by index
     * 
     * \param index Index of the grade in the vector
     * \throws MyException if the index is out of bounds (index >= size)
     */
    void removeGrade(size_t index);

    /**
     * \brief Gets the list of grades for a specific student
     * 
     * Returns a vector of raw pointers to Grade objects belonging to this subject. 
     * The lifetime of these pointers is tied to the Subject object's lifetime.
     * 
     * \param studentId Student ID
     * \return Vector of pointers to the student's grades (can be empty)
     */
    std::vector<Grade*> getGradesForStudent(unsigned int studentId) const;

    /**
     * \brief Gets the total number of grades for the subject
     * \return Size of the grades vector
     */
    size_t getGradesCount() const;
};