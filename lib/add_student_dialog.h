#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>

/**
 * \file add_student_dialog.h
 * \brief Declaration of the AddStudentDialog class
 * 
 * Contains the definition of the Qt dialog window for adding a new student to the electronic gradebook.
 */

/**
 * \class AddStudentDialog
 * \brief Qt dialog window for adding a student
 * 
 * Allows the user to input the student's personal details (name, phone, email) and their study group number.
 * Provides simple getter methods to retrieve the entered data after the dialog is accepted.
 */
class AddStudentDialog : public QDialog {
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
     * Initializes the dialog UI with input fields and OK/Cancel buttons.
     * 
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit AddStudentDialog(QWidget* parent = nullptr);

    /**
     * \brief Gets the entered first name
     * \return First name as a QString
     */
    QString getFirstName() const;

    /**
     * \brief Gets the entered last name
     * \return Last name as a QString
     */
    QString getLastName() const;

    /**
     * \brief Gets the entered middle name
     * \return Middle name as a QString
     */
    QString getMiddleName() const;

    /**
     * \brief Gets the entered phone number
     * \return Phone number as a QString
     */
    QString getPhone() const;

    /**
     * \brief Gets the entered email address
     * \return Email address as a QString
     */
    QString getEmail() const;

    /**
     * \brief Gets the entered study group number
     * \return Group number as a QString
     */
    QString getGroupNumber() const;
};