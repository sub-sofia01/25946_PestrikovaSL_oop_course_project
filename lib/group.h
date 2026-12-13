#pragma once
#include <string>
#include <vector>

class Student;

/**
 * \file group.h
 * \brief Declaration of the Group class
 * 
 * Contains the definition of the study group class that join students 
 * and stores information about the faculty and semester number.
 */

/**
 * \class Group
 * \brief Class representing a study group
 * 
 * Encapsulates study group data: number, faculty, current semester, 
 * and a list of pointers to student objects. Ensures strict data validation 
 * when setting properties and managing group members by throwing MyException.
 */
class Group {
private:
    std::string number; ///< Study group number
    std::vector<Student*> students; ///< List of pointers to students in the group
    std::string faculty; ///< Faculty name
    unsigned int semNumber; ///< Current semester number (from 1 to 10)

public:
    /**
     * \brief Default constructor
     * 
     * Initializes group number and faculty with empty strings, 
     * and semester number to 0.
     */
    Group();

    /**
     * \brief Parameterized constructor
     * 
     * \param number Group number
     * \param facult Faculty name
     * \param semNumber Semester number
     * \throws MyException if the group number or faculty is empty or the semester number is invalid.
     */
    Group(const std::string& number, const std::string& facult, unsigned int semNumber);

    /**
     * \brief Default destructor
     */
    ~Group() = default;

    /**
     * \brief Gets the group number
     * \return Constant reference to the group number string
     */
    const std::string& getNumber() const;

    /**
     * \brief Gets the list of students
     * \return Constant reference to the vector of student pointers
     */
    const std::vector<Student*>& getStudents() const;

    /**
     * \brief Gets the faculty name
     * \return Constant reference to the faculty string
     */
    const std::string& getFaculty() const;

    /**
     * \brief Gets the semester number
     * \return Current semester number
     */
    unsigned int getSemNumber() const;

    /**
     * \brief Gets the current number of students in the group
     * \return Size of the student vector
     */
    size_t getSize() const;

    /**
     * \brief Sets the group number
     * 
     * \param number New group number
     * \throws MyException if the provided string is empty
     */
    void setNumber(const std::string& number);

    /**
     * \brief Sets the faculty name
     * 
     * \param faculty New faculty name
     * \throws MyException if the provided string is empty
     */
    void setFaculty(const std::string& faculty);

    /**
     * \brief Sets the semester number
     * 
     * \param semNumber New semester number
     * \throws MyException if the semester number is 0 or greater than 10
     */
    void setSemNumber(unsigned int semNumber);

    /**
     * \brief Adds a student to the group
     * 
     * \param student Pointer to the student to add
     * \throws MyException if the student pointer is nullptr or if the student is already in this group
     */
    void addStudent(Student* student);

    /**
     * \brief Removes a student from the group
     * 
     * If the student is not found in the group, the method completes without errors.
     * \param student Pointer to the student to remove
     */
    void removeStudent(Student* student);

    /**
     * \brief Checks if a student is in the group
     * 
     * \param student Pointer to the student to check
     * \return true if the student is found in the group list, false else
     */
    bool hasStudent(Student* student) const;
};