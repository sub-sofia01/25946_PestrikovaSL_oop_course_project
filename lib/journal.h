#pragma once

#include <memory>
#include <string>
#include <vector>

#include "data_storage.h"
#include "database_manager.h"
#include "grade_service.h"
#include "report_service.h"

class Student;
class Teacher;
class Subject;
class Group;
class Grade;

class StudentReport;
class GroupReport;
class SubjectReport;

/**
 * \file journal.h
 * \brief Declaration of the main Journal class
 * 
 * Contains the definition of the main facade class for the electronic gradebook.
 */

/**
 * \class Journal
 * \brief Main facade class for the electronic gradebook
 * 
 * Manages all core operations: data storage, database saving/loading, 
 * student/teacher/subject/group management, grade processing, and report generation.
 * Uses smart pointers to manage its internal services.
 */
class Journal {
private:
    std::unique_ptr<DataStorage> storage; ///< Main in-memory data storage
    std::unique_ptr<DatabaseManager> dbManager; ///< Database manager for persistence
    std::unique_ptr<GradeService> gradeService; ///< Service for grade-related business logic
    std::unique_ptr<ReportService> reportService; ///< Service for report generation

public:
    /**
     * \brief Parameterized constructor
     * 
     * Initializes storage, database manager, grade service, and report service.
     * Also initializes the database connection.
     * 
     * \param dbPath Path to the database file
     */
    Journal(const std::string& dbPath);

    /**
     * \brief Default destructor
     */
    ~Journal() = default;

    // Save and Load

    /**
     * \brief Saves all current data to the database
     */
    void saveToDatabase();

    /**
     * \brief Clears current storage and loads all data from the database
     */
    void loadFromDatabase();

    // Students

    /**
     * \brief Adds a new student to the storage
     * \param student Smart pointer to the student
     */
    void addStudent(std::unique_ptr<Student> student);

    /**
     * \brief Finds a student by ID
     * \param id Student ID
     * \return Pointer to the student, or nullptr if not found
     */
    Student* findStudentById(unsigned int id) const;

    /**
     * \brief Finds all students in a specific group
     * \param groupNumber Group number
     * \return Vector of pointers to students
     */
    std::vector<Student*> findStudentsByGroup(const std::string& groupNumber) const;

    /**
     * \brief Removes a student by ID
     * \param id Student ID
     */
    void removeStudent(unsigned int id);

    /**
     * \brief Gets all students
     * \return Vector of pointers to all students
     */
    std::vector<Student*> getAllStudents() const;

    /**
     * \brief Adds a student and links them to a specific group
     * \param student Smart pointer to the student
     * \param groupNumber Group number to link to
     */
    void addStudentWithGroup(std::unique_ptr<Student> student, const std::string& groupNumber);

    /**
     * \brief Removes a student and unlinks them from their group
     * \param studentId Student ID
     * \throws MyException if the student is not found
     */
    void removeStudentWithGroup(unsigned int studentId);

    /**
     * \brief Updates student data and handles group change if necessary
     * \param studentId Student ID
     * \param firstName New first name
     * \param lastName New last name
     * \param middleName New middle name
     * \param phone New phone number
     * \param email New email
     * \param groupNumber New group number
     * \throws MyException if the student is not found
     */
    void updateStudent(unsigned int studentId, const std::string& firstName, const std::string& lastName,
                        const std::string& middleName, const std::string& phone, const std::string& email,
                        const std::string& groupNumber);

    /**
     * \brief Checks if a student's email is unique
     * \param email Email to check
     * \param excludeId Student ID to exclude from the check
     * \return true if the email is unique, false otherwise
     */
    bool isStudentEmailUnique(const std::string& email, unsigned int excludeId = 0) const;

    // Teachers

    /**
     * \brief Adds a new teacher to the storage
     * \param teacher Smart pointer to the teacher
     */
    void addTeacher(std::unique_ptr<Teacher> teacher);

    /**
     * \brief Finds a teacher by ID
     * \param id Teacher ID
     * \return Pointer to the teacher, or nullptr if not found
     */
    Teacher* findTeacherById(unsigned int id) const;

    /**
     * \brief Removes a teacher by ID
     * \param id Teacher ID
     */
    void removeTeacher(unsigned int id);

    /**
     * \brief Gets all teachers
     * \return Vector of pointers to all teachers
     */
    std::vector<Teacher*> getAllTeachers() const;

    /**
     * \brief Updates teacher data
     * \param teacherId Teacher ID
     * \param firstName New first name
     * \param lastName New last name
     * \param middleName New middle name
     * \param phone New phone number
     * \param email New email
     * \param department New department
     * \param degree New academic degree
     * \param title New academic title
     * \throws MyException if the teacher is not found
     */
    void updateTeacher(unsigned int teacherId, const std::string& firstName, const std::string& lastName,
                    const std::string& middleName, const std::string& phone, const std::string& email,
                    const std::string& department, const std::string& degree, const std::string& title);

    // Subjects

    /**
     * \brief Adds a new subject to the storage
     * \param subject Smart pointer to the subject
     */
    void addSubject(std::unique_ptr<Subject> subject);

    /**
     * \brief Finds a subject by ID
     * \param id Subject ID
     * \return Pointer to the subject, or nullptr if not found
     */
    Subject* findSubjectById(unsigned int id) const;

    /**
     * \brief Removes a subject by ID
     * \param id Subject ID
     */
    void removeSubject(unsigned int id);

    /**
     * \brief Gets all subjects
     * \return Vector of pointers to all subjects
     */
    std::vector<Subject*> getAllSubjects() const;

    /**
     * \brief Updates subject data and assigns a lecturer
     * \param subjectId Subject ID
     * \param name New subject name
     * \param gradeType New grading type
     * \param hours New number of hours
     * \param lectorId New lecturer ID (0 to remove lecturer)
     * \throws MyException if the subject is not found
     */
    void updateSubject(unsigned int subjectId, const std::string& name, GradeType gradeType,
                        unsigned int hours, unsigned int lectorId);

    // === Groups ===

    /**
     * \brief Adds a new group to the storage
     * \param group Smart pointer to the group
     */
    void addGroup(std::unique_ptr<Group> group);

    /**
     * \brief Finds a group by its number
     * \param number Group number
     * \return Pointer to the group, or nullptr if not found
     */
    Group* findGroupByNumber(const std::string& number) const;

    /**
     * \brief Removes a group by its number
     * \param number Group number
     */
    void removeGroup(const std::string& number);

    /**
     * \brief Gets all groups
     * \return Vector of pointers to all groups
     */
    std::vector<Group*> getAllGroups() const;

    /**
     * \brief Adds a new group and links existing students to it
     * \param group Smart pointer to the group
     */
    void addGroupWithStudents(std::unique_ptr<Group> group);

    /**
     * \brief Updates group data (faculty and semester)
     * \param groupNumber Group number
     * \param faculty New faculty name
     * \param semNumber New semester number
     * \throws MyException if the group is not found
     */
    void updateGroup(const std::string& groupNumber, const std::string& faculty, unsigned int semNumber);

    // === Grades ===

    /**
     * \brief Adds a grade for a student in a subject
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \param grade Smart pointer to the grade
     */
    void addGrade(unsigned int studentId, unsigned int subjectId, 
                  std::unique_ptr<Grade> grade);

    /**
     * \brief Removes a grade by index from a subject
     * \param subjectId Subject ID
     * \param gradeIndex Index of the grade
     */
    void removeGrade(unsigned int subjectId, size_t gradeIndex);

    /**
     * \brief Gets all grades for a student in a subject
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \return Vector of pointers to grades
     */
    std::vector<Grade*> getStudentGrades(unsigned int studentId, 
                                         unsigned int subjectId) const;

    /**
     * \brief Calculates the average grade for a student in a subject
     * \param studentId Student ID
     * \param subjectId Subject ID
     * \return Average grade
     */
    double calculateStudentAverage(unsigned int studentId, 
                                   unsigned int subjectId) const;

    /**
     * \brief Calculates the overall GPA for a student
     * \param studentId Student ID
     * \return General GPA
     */
    double calculateStudentGPA(unsigned int studentId) const;

    // Reports

    /**
     * \brief Creates a performance report for a specific student
     * \param studentId Student ID
     * \return Smart pointer to the created StudentReport
     */
    std::unique_ptr<StudentReport> createStudentReport(unsigned int studentId) const;

    /**
     * \brief Creates a performance report for a specific group
     * \param groupNumber Group number
     * \return Smart pointer to the created GroupReport
     */
    std::unique_ptr<GroupReport> createGroupReport(const std::string& groupNumber) const;

    /**
     * \brief Creates a performance report for a specific subject
     * \param subjectId Subject ID
     * \return Smart pointer to the created SubjectReport
     */
    std::unique_ptr<SubjectReport> createSubjectReport(unsigned int subjectId) const;
};