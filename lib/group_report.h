#pragma once
#include "report.h"
#include <vector>
#include <map>

class Group;
class Subject;
class Student;

/**
 * \file group_report.h
 * \brief Declaration of the GroupReport class
 * 
 * Contains the definition of the report class for analyzing 
 * a specific group's performance across multiple subjects.
 */

/**
 * \class GroupReport
 * \brief Report class for group performance analysis
 * 
 * Inherits from Report and generates a detailed analysis of all students 
 * in a specific group across multiple subjects. Calculates average grades 
 * per subject and per student, overall average, success percentage, 
 * and identifies students with debts (average < 3.0).
 * Uses Qt framework (QString) for text formatting.
 */
class GroupReport : public Report {
private:
    Group* group; ///< Pointer to the group being analyzed
    std::vector<Subject*> subjects; ///< List of subjects the group is studying
    
    double generalAvgPoint; ///< Overall average grade across all students
    double successPercent; ///< Percentage of students with average >= 3.0
    size_t totalStudents; ///< Total number of students in the group
    std::map<Subject*, double> subjectAverages; ///< Map of subject pointers to their average grades
    std::map<Student*, double> studentAverages; ///< Map of student pointers to their average grades
    std::map<Student*, std::vector<Subject*>> debtors; ///< Map of students with debts to their debt subjects

    /**
     * \brief Calculates the overall average grade
     * 
     * Computes the average of all student averages (excluding students with 0.0).
     * \return Overall average grade, or 0.0 if no grades exist
     */
    double calculateGeneralAvgPoint() const;

    /**
     * \brief Calculates the percentage of students with average grade >= 3.0
     * \return Success percentage (0.0 to 100.0), or 0.0 if no students have grades
     */
    double calculateSuccessPercent() const;

    /**
     * \brief Counts the total number of students in the group
     * \return Total number of students
     */
    size_t cntTotalStudents() const;

    /**
     * \brief Calculates average grades for each subject
     * 
     * For each subject, computes the average of all student averages in the group.
     * \return Map of subject pointers to their average grades
     */
    std::map<Subject*, double> calculateSubjectAverages() const;

    /**
     * \brief Calculates average grades for each student
     * 
     * For each student, computes the average across all subjects.
     * \return Map of student pointers to their average grades
     */
    std::map<Student*, double> calculateStudentAverages() const;

    /**
     * \brief Finds students with debts (average < 3.0 in at least one subject)
     * 
     * Filters students who have average > 0.0 and < 3.0 in any subject.
     * \return Map of student pointers to their debt subject lists
     */
    std::map<Student*, std::vector<Subject*>> findDebtors() const;

    /**
     * \brief Calculates a student's average grade in a specific subject
     * 
     * \param student Pointer to the student
     * \param subject Pointer to the subject
     * \return Average grade, or 0.0 if the student has no grades in the subject
     */
    double getStudentAvgInSubject(Student* student, Subject* subject) const;

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param group Pointer to the group to analyze
     * \param subjects List of subjects the group is studying
     * \param title Report title
     * \throws MyException if group is nullptr or subjects list is empty
     */
    GroupReport(Group* group, const std::vector<Subject*>& subjects, const std::string& title);

    /**
     * \brief Default destructor
     */
    ~GroupReport() override = default;

    /**
     * \brief Generates the report data
     * 
     * Calculates all statistics: total students, subject averages, 
     * student averages, overall average, success percentage, and debtors.
     */
    void generate() override;

    /**
     * \brief Gets the report content as formatted text
     * 
     * Returns a QString containing the full report with title, date, 
     * total students, overall average, success percentage, subject averages, 
     * student averages, and list of debtors with their debt subjects.
     * \return Report content as QString
     */
    QString getReportText() const override;

    /**
     * \brief Gets the report type
     * \return ReportType::GroupReport
     */
    ReportType getReportType() const override;

    /**
     * \brief Gets the overall average grade
     * \return Overall average grade across all students
     */
    double getGeneralAvgPoint() const;

    /**
     * \brief Gets the success percentage
     * \return Percentage of students with average >= 3.0 (0.0 to 100.0)
     */
    double getSuccessPercent() const;

    /**
     * \brief Gets the total number of students
     * \return Total number of students in the group
     */
    size_t getTotalStudents() const;

    /**
     * \brief Gets the map of subject averages
     * \return Constant reference to the map of subject pointers to their averages
     */
    const std::map<Subject*, double>& getSubjectAverages() const;

    /**
     * \brief Gets the map of student averages
     * \return Constant reference to the map of student pointers to their averages
     */
    const std::map<Student*, double>& getStudentAverages() const;

    /**
     * \brief Gets the map of debtors
     * \return Constant reference to the map of student pointers to their debt subject lists
     */
    const std::map<Student*, std::vector<Subject*>>& getDebtors() const;
};