#pragma once

#include <memory>
#include <string>

class DataStorage;
class Report;
class StudentReport;
class GroupReport;
class SubjectReport;

/**
 * \file report_service.h
 * \brief Declaration of the ReportService class
 * 
 * Contains the definition of the service class for creating 
 * different types of reports in the electronic gradebook.
 */

/**
 * \class ReportService
 * \brief Service class for creating reports
 * 
 * Implements the Factory design pattern to create specific report objects (StudentReport, GroupReport, SubjectReport).
 * Uses a DataStorage object to access students, groups, and subjects.
 * Returns smart pointers for automatic memory management.
 */
class ReportService {
private:
    DataStorage* storage; ///< Pointer to the data storage

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param storage Pointer to the DataStorage object
     * \throws MyException if the storage pointer is nullptr
     */
    ReportService(DataStorage* storage);

    /**
     * \brief Default destructor
     */
    ~ReportService() = default;

    /**
     * \brief Creates a report for a specific student
     * 
     * Finds the student by ID and collects all subjects from the storage to generate a student report.
     * 
     * \param studentId Student ID
     * \return Smart pointer to the created StudentReport
     * \throws MyException if the student is not found or no subjects exist in the system
     */
    std::unique_ptr<StudentReport> createStudentReport(unsigned int studentId) const;

    /**
     * \brief Creates a report for a specific group
     * 
     * Finds the group by its number and collects all subjects from the storage to generate a group report.
     * 
     * \param groupNumber Group number string
     * \return Smart pointer to the created GroupReport
     * \throws MyException if the group is not found or no subjects exist in the system
     */
    std::unique_ptr<GroupReport> createGroupReport(const std::string& groupNumber) const;

    /**
     * \brief Creates a report for a specific subject
     * 
     * Finds the subject by ID and collects all groups from the storage to generate a subject report.
     * 
     * \param subjectId Subject ID
     * \return Smart pointer to the created SubjectReport
     * \throws MyException if the subject is not found or no groups exist in the system
     */
    std::unique_ptr<SubjectReport> createSubjectReport(unsigned int subjectId) const;
};