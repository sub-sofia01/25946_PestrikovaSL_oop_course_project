#pragma once
#include "report.h"
#include <vector>
#include <map>

class Group;
class Subject;

/**
 * \file subject_report.h
 * \brief Declaration of the SubjectReport class
 * 
 * Contains the definition of the report class for analyzing 
 * student performance in a specific subject across multiple groups.
 */

/**
 * \class SubjectReport
 * \brief Report class for subject performance analysis
 * 
 * Inherits from Report and generates a detailed analysis of student grades for a specific subject.
 * Calculates average grades per group, overall average, and identifies underperforming groups.
 * Uses Qt framework (QString) for text formatting.
 */
class SubjectReport : public Report {
private:
    Subject* subject; ///< Pointer to the subject being analyzed
    std::vector<Group*> groups; ///< List of groups studying the subject
    
    double avgGrade; ///< Overall average grade across all groups
    size_t cntStudents; ///< Total number of students studying the subject
    std::map<Group*, double> groupsAvg; ///< Map of group pointers to their average grades
    std::map<Group*, double> underperformingGroups; ///< Map of groups with average < 3.0

    /**
     * \brief Calculates the overall average grade
     * 
     * Computes the average of all group averages (excluding groups with 0.0).
     * \return Overall average grade, or 0.0 if no grades exist
     */
    double calculateAvgGrade() const;

    /**
     * \brief Counts the total number of students across all groups
     * \return Total number of students
     */
    size_t countStudents() const;

    /**
     * \brief Calculates average grades for each group
     * 
     * For each group, computes the average of all student averages 
     * (students with no grades are excluded from the calculation).
     * \return Map of group pointers to their average grades
     */
    std::map<Group*, double> calculateGroupsAvg() const;

    /**
     * \brief Finds groups with average grade below 3.0
     * 
     * Filters groupsAvg to find groups with average > 0.0 and < 3.0.
     * \return Map of underperforming group pointers to their average grades
     */
    std::map<Group*, double> findUnderperformingGroups() const;

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param subject Pointer to the subject to analyze
     * \param groups List of groups studying the subject
     * \param title Report title
     * \throws MyException if subject is nullptr or groups list is empty
     */
    SubjectReport(Subject* subject, const std::vector<Group*>& groups, const std::string& title);

    /**
     * \brief Default destructor
     */
    ~SubjectReport() override = default;

    /**
     * \brief Generates the report data
     * 
     * Calculates all statistics: total students, group averages, 
     * overall average, and underperforming groups.
     */
    void generate() override;

    /**
     * \brief Gets the report content as formatted text
     * 
     * Returns a QString containing the full report with title, date, 
     * lecturer info, overall average, student count, group averages, 
     * and list of underperforming groups.
     * \return Report content as QString
     */
    QString getReportText() const override;

    /**
     * \brief Gets the report type
     * \return ReportType::SubjectReport
     */
    ReportType getReportType() const override;

    /**
     * \brief Gets the overall average grade
     * \return Overall average grade
     */
    double getAvgGrade() const;

    /**
     * \brief Gets the total number of students
     * \return Total number of students across all groups
     */
    size_t getCntStudents() const;

    /**
     * \brief Gets the map of group averages
     * \return Constant reference to the map of group pointers to their averages
     */
    const std::map<Group*, double>& getGroupsAvg() const;

    /**
     * \brief Gets the map of underperforming groups
     * \return Constant reference to the map of underperforming group pointers to their averages
     */
    const std::map<Group*, double>& getUnderperformingGroups() const;
};