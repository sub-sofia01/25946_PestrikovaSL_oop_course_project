#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QStackedWidget>

class Journal;

/**
 * \file add_grade_dialog.h
 * \brief Declaration of the AddGradeDialog class
 * 
 * Contains the definition of the Qt dialog window for adding a new grade to the electronic gradebook.
 */

/**
 * \class AddGradeDialog
 * \brief Qt dialog window for adding a grade
 * 
 * Allows the user to select a student, a subject, and a grade type. 
 * Dynamically updates the input fields based on the selected grade type
 */
class AddGradeDialog : public QDialog {
    Q_OBJECT

private:
    Journal* journal; ///< Pointer to the main journal object
    
    QComboBox* studentCombo; ///< Combo box for selecting a student
    QComboBox* subjectCombo; ///< Combo box for selecting a subject
    QComboBox* gradeTypeCombo; ///< Combo box for selecting the grade type
    QStackedWidget* fieldsStack; ///< Stack widget for switching between grade-specific fields

    // Fields for ExamGrade
    QDoubleSpinBox* examValueSpin; ///< Numeric value input for exam
    QCheckBox* examPassedCheck; ///< Pass/fail checkbox for exam

    // Fields for TestGrade
    QCheckBox* testPassedCheck; ///< Pass/fail checkbox for test

    // Fields for LabGrade
    QSpinBox* labNumberSpin; ///< Lab work number input
    QDoubleSpinBox* labValueSpin; ///< Numeric value input for lab
    QCheckBox* labPassedCheck; ///< Pass/fail checkbox for lab

    // Fields for CourseworkGrade
    QLineEdit* courseworkTopicEdit; ///< Topic input for coursework
    QDoubleSpinBox* courseworkValueSpin; ///< Numeric value input for coursework
    QCheckBox* courseworkPassedCheck; ///< Pass/fail checkbox for coursework

    // Common field
    QLineEdit* commentEdit; ///< Comment input field

    /**
     * \brief Creates and configures all input fields for different grade types
     * 
     * Adds the field widgets to the QStackedWidget in the same order 
     * as the grade types in the combo box.
     */
    void createFields();

    /**
     * \brief Slot triggered when the grade type combo box selection changes
     * 
     * Switches the visible widget in the QStackedWidget to match the selected index.
     * \param index The new index of the grade type combo box
     */
    void onGradeTypeChanged(int index);

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog, populates student and subject combo boxes 
     * from the journal, and sets up the UI layout.
     * 
     * \param journal Pointer to the main journal object
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit AddGradeDialog(Journal* journal, QWidget* parent = nullptr);

    /**
     * \brief Gets the selected student ID
     * \return Student ID from the combo box
     */
    unsigned int getStudentId() const;

    /**
     * \brief Gets the selected subject ID
     * \return Subject ID from the combo box
     */
    unsigned int getSubjectId() const;

    /**
     * \brief Gets the selected grade type index
     * \return Index of the selected grade type (0: Exam, 1: Test, 2: Lab, 3: Coursework)
     */
    int getGradeType() const;

    /**
     * \brief Gets the numeric grade value
     * \return Grade value based on the currently selected grade type
     */
    double getValue() const;

    /**
     * \brief Gets the pass/fail status
     * \return true if the pass checkbox is checked, false else
     */
    bool getPassed() const;

    /**
     * \brief Gets the lab work number
     * \return Lab number (only valid if grade type is Lab)
     */
    unsigned int getLabNumber() const;

    /**
     * \brief Gets the coursework topic
     * \return Topic string (only valid if grade type is Coursework)
     */
    QString getTopic() const;

    /**
     * \brief Gets the comment text
     * \return Comment string entered by the user
     */
    QString getComment() const;
};