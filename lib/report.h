#pragma once
#include <string>
#include <ctime>
#include "enums.h"
#include <QString>

/**
 * \file report.h
 * \brief Declaration of the abstract base Report class
 * 
 * Contains the definition of the base class for generating reports 
 * in the electronic gradebook system.
 */

/**
 * \class Report
 * \brief Abstract base class for reports
 * 
 * It is the parent class for all specific report types. 
 * Stores common attributes: report title and date.
 * Contains pure virtual functions that must be implemented by derived classes.
 */
class Report {
private:
    std::string title; ///< Report title
    std::time_t date; ///< Report generation date

public:
    /**
     * \brief Parameterized constructor
     * 
     * \param title Report title
     * \param date Report generation date
     */
    Report(const std::string& title, std::time_t date);

    /**
     * \brief Virtual default destructor
     * 
     * Provide correct cleanup when deleting derived class objects using a base class pointer.
     */
    virtual ~Report() = default;

    /**
     * \brief Gets the report title
     * \return Constant reference to the title string
     */
    const std::string& getTitle() const;

    /**
     * \brief Gets the report generation date
     * \return Date in timestamp format
     */
    std::time_t getDate() const;

    /**
     * \brief Gets the date in a readable format
     * 
     * Converts the internal date representation to a "DD.MM.YYYY HH:MM" string using Qt's QDateTime class.
     * \return Formatted date string
     */
    std::string getDisplayTime() const;

    /**
     * \brief Generates the report content
     * 
     * Pure virtual function, must be implemented in derived classes.
     * Typically prepares internal data structures before calling getReportText().
     */
    virtual void generate() = 0;

    /**
     * \brief Gets the report content as text
     * 
     * Pure virtual function, must be implemented in derived classes.
     * Returns the formatted report content as a QString for Qt integration.
     * \return Report content as QString
     */
    virtual QString getReportText() const = 0;

    /**
     * \brief Gets the report type
     * 
     * Pure virtual function, must be implemented in derived classes.
     * \return Value from the ReportType enum
     */
    virtual ReportType getReportType() const = 0;
};