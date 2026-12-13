#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

/**
 * \file add_teacher_dialog.h
 * \brief Declaration of the AddTeacherDialog class
 * 
 * Contains the definition of the Qt dialog window for adding a new teacher to the electronic gradebook.
 */

/**
 * \class AddTeacherDialog
 * \brief Qt dialog window for adding a teacher
 * 
 * Allows the user to input the teacher's personal details and academic information. 
 * Provides simple getter methods to retrieve the entered data after the dialog is accepted.
 */
class AddTeacherDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* firstNameEdit; ///< Line edit for the first name
    QLineEdit* lastNameEdit; ///< Line edit for the last name
    QLineEdit* middleNameEdit; ///< Line edit for the middle name
    QLineEdit* phoneEdit; ///< Line edit for the phone number
    QLineEdit* emailEdit; ///< Line edit for the email address
    QLineEdit* departmentEdit; ///< Line edit for the department name
    QLineEdit* degreeEdit; ///< Line edit for the academic degree
    QLineEdit* titleEdit; ///< Line edit for the academic title

public:
    /**
     * \brief Constructor
     * 
     * Initializes the dialog UI with input fields and OK/Cancel buttons.
     * 
     * \param parent Parent QWidget (default is nullptr)
     */
    explicit AddTeacherDialog(QWidget* parent = nullptr);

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
     * \brief Gets the entered department name
     * \return Department name as a QString
     */
    QString getDepartment() const;

    /**
     * \brief Gets the entered academic degree
     * \return Academic degree as a QString
     */
    QString getAcademicDegree() const;

    /**
     * \brief Gets the entered academic title
     * \return Academic title as a QString
     */
    QString getAcademicTitle() const;
};