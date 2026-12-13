#pragma once
#include "report.h"
#include <vector>
#include <map>

class Student;
class Subject;

/**
 * \file student_report.h
 * \brief Declaration of the StudentReport class
 * 
 * Contains the definition of the report class for analyzing 
 * a specific student's performance across multiple subjects.
 */

/**
 * \class StudentReport
 * \brief Report class for student performance analysis
 * 
 * Inherits from Report and generates a detailed analysis of a student's grades across multiple subjects.
 * Calculates average grades per subject, overall average, and identifies subjects with debts.
 * Uses Qt framework (QString) for text formatting.
 */
class StudentReport : public Report {
private:
    Student* student; ///< Pointer to the student being analyzed
    std::vector<Subject*> subjects; ///< List of subjects the student is studying
    
    double generalAvgPoint; ///< Overall average grade across all subjects
    std::vector<Subject*> debts; ///< List of subjects with average < 3.0
    std::map<Subject*, double> averages; ///< Map of subject pointers to their average grades

    /**
     * \brief Calculates the overall average grade
     * 
     * Computes the average of all subject averages.
     * \return Overall average grade, or 0.0 if no grades exist
     */
    double calculateGeneralAvgPoint() const;

    /**
     * \brief Finds subjects with average grade below 3.0
     * 
     * Filters averages to find subjects with average > 0.0 and < 3.0.
     * \return Vector of subject pointers with debts
     */
    std::vector<Subject*> findDebts() const;

    /**
     * \brief Calculates average grades for each subject
     * 
     * For each subject, computes the average of all student's grades.
     * \return Map of subject pointers to their average grades
     */
    std::map<Subject*, double> calculateAverages() const;

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param student Pointer to the student to analyze
     * \param subjects List of subjects the student is studying
     * \param title Report title
     * \throws MyException if student is nullptr or subjects list is empty
     */
    StudentReport(Student* student, const std::vector<Subject*>& subjects, const std::string& title);

    /**
     * \brief Default destructor
     */
    ~StudentReport() override = default;

    /**
     * \brief Generates the report data
     * 
     * Calculates all statistics: subject averages, overall average, and debts.
     */
    void generate() override;

    /**
     * \brief Gets the report content as formatted text
     * 
     * Returns a QString containing the full report with title, date, 
     * group number, overall average, subject averages, and list of debts.
     * \return Report content as QString
     */
    QString getReportText() const override;

    /**
     * \brief Gets the report type
     * \return ReportType::StudentReport
     */
    ReportType getReportType() const override;

    /**
     * \brief Gets the overall average grade
     * \return Overall average grade across all subjects
     */
    double getGeneralAvgPoint() const;

    /**
     * \brief Gets the list of subjects with debts
     * \return Constant reference to the vector of subject pointers with average < 3.0
     */
    const std::vector<Subject*>& getDebts() const;

    /**
     * \brief Gets the map of subject averages
     * \return Constant reference to the map of subject pointers to their averages
     */
    const std::map<Subject*, double>& getAverages() const;
};