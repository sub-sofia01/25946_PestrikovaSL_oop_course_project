#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

class Journal;
class Subject;

/**
 * \file edit_subject_dialog.h
 * \brief Declaration of the EditSubjectDialog class
 * 
 * Contains the definition of the Qt dialog window for editing an existing subject in the electronic gradebook.
 */

/**
 * \class EditSubjectDialog
 * \brief Qt dialog window for editing a subject
 * 
 * Allows the user to view and modify a subject's name, grading type, 
 * number of hours, and assigned lecturer. Pre-fills all input fields 
 * with the current data from the provided Subject object.
 */
class EditSubjectDialog : public QDialog {
    Q_OBJECT

private:
    Journal* journal; ///< Pointer to the main journal object
    QLineEdit* nameEdit; ///< Line edit for the subject name
    QComboBox* gradeTypeCombo; ///< Combo box for the grading type
    QSpinBox* hoursSpin; ///< Spin box for the number of academic hours
    QComboBox* lectorCombo; ///< Combo box for selecting a lecturer

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI, populates the lecturer combo box from the journal, 
     * and pre-fills all input fields with the current data from the provided Subject.
     * 
     * \param journal Pointer to the main journal object
     * \param subject Pointer to the Subject object to edit
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit EditSubjectDialog(Journal* journal, Subject* subject, QWidget* parent = nullptr);

    /**
     * \brief Gets the entered or updated subject name
     * \return Subject name as a QString
     */
    QString getName() const;

    /**
     * \brief Gets the selected grading type index
     * \return Index of the selected type (0=Exam, 1=Test, 2=Lab, 3=Coursework)
     */
    int getGradeType() const;

    /**
     * \brief Gets the entered or updated number of academic hours
     * \return Number of hours as an unsigned integer
     */
    unsigned int getHours() const;

    /**
     * \brief Gets the selected lecturer ID
     * \return Lecturer ID, or 0 if lecturer isn't selected
     */
    unsigned int getLectorId() const;
};