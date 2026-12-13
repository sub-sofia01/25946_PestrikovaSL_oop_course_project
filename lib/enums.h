#pragma once

/**
 * \file enums.h
 * \brief Declaration of project enumerations
 * 
 * Contains typed enums (enum class) used to represent grade and report types.
 */

/**
 * \enum GradeType
 * \brief Enumeration of possible assessment types
 */
enum class GradeType { EXAM, TEST, LAB, COURSEWORK };

/**
 * \enum ReportType
 * \brief Enumeration of available report types
 */
enum class ReportType {StudentReport, GroupReport, SubjectReport};