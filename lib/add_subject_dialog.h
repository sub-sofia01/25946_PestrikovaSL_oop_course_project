#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

class Journal;

/**
 * \file add_subject_dialog.h
 * \brief Declaration of the AddSubjectDialog class
 * 
 * Contains the definition of the Qt dialog window for adding a new subject 
 * to the electronic gradebook.
 */

/**
 * \class AddSubjectDialog
 * \brief Qt dialog window for adding a subject
 * 
 * Allows the user to input the subject name, grading type, number of hours, 
 * and select an optional lecturer from the existing list of teachers.
 */
class AddSubjectDialog : public QDialog {
    Q_OBJECT

private:
    Journal* journal; ///< Pointer to the main journal object
    QLineEdit* nameEdit; ///< Line edit for the subject name
    QComboBox* gradeTypeCombo; ///< Combo box for the grading type (Exam, Test, Coursework)
    QSpinBox* hoursSpin; ///< Spin box for the number of academic hours
    QComboBox* lectorCombo; ///< Combo box for selecting a lecturer

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI, populates the lecturer combo box from the journal, 
     * and sets up the input fields.
     * 
     * \param journal Pointer to the main journal object
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit AddSubjectDialog(Journal* journal, QWidget* parent = nullptr);

    /**
     * \brief Gets the entered subject name
     * \return Subject name as a QString
     */
    QString getName() const;

    /**
     * \brief Gets the selected grading type index
     * \return Index of the selected type (0 = Exam, 1 = Test, 2 = Coursework)
     */
    int getGradeType() const;

    /**
     * \brief Gets the entered number of academic hours
     * \return Number of hours as an unsigned integer
     */
    unsigned int getHours() const;

    /**
     * \brief Gets the selected lecturer ID
     * \return Lecturer ID, or 0 if lecturer isn't selected
     */
    unsigned int getLectorId() const;
};