#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

class Student;

/**
 * \file edit_student_dialog.h
 * \brief Declaration of the EditStudentDialog class
 * 
 * Contains the definition of the Qt dialog window for editing an existing 
 * student's information in the electronic gradebook.
 */

/**
 * \class EditStudentDialog
 * \brief Qt dialog window for editing a student
 * 
 * Allows the user to view and modify a student's personal details and study group number.
 * Pre-fills all input fields with the current data from the provided Student object.
 */
class EditStudentDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* firstNameEdit; ///< Line edit for the first name
    QLineEdit* lastNameEdit; ///< Line edit for the last name
    QLineEdit* middleNameEdit; ///< Line edit for the middle name
    QLineEdit* phoneEdit; ///< Line edit for the phone number
    QLineEdit* emailEdit; ///< Line edit for the email address
    QLineEdit* groupEdit; ///< Line edit for the study group number

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI and pre-fills the input fields 
     * with the current data from the provided Student object.
     * 
     * \param student Pointer to the Student object to edit
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit EditStudentDialog(Student* student, QWidget* parent = nullptr);

    /**
     * \brief Gets the entered or updated first name
     * \return First name as a QString
     */
    QString getFirstName() const;

    /**
     * \brief Gets the entered or updated last name
     * \return Last name as a QString
     */
    QString getLastName() const;

    /**
     * \brief Gets the entered or updated middle name
     * \return Middle name as a QString
     */
    QString getMiddleName() const;

    /**
     * \brief Gets the entered or updated phone number
     * \return Phone number as a QString
     */
    QString getPhone() const;

    /**
     * \brief Gets the entered or updated email address
     * \return Email address as a QString
     */
    QString getEmail() const;

    /**
     * \brief Gets the entered or updated study group number
     * \return Group number as a QString
     */
    QString getGroupNumber() const;
};