#pragma once
#include <string>
#include "my_exception.h"

/**
 * \file person.h
 * \brief Declaration of the base Person class
 * 
 * Contains the definition of the base class for representing a person in the electronic gradebook.
 */

/**
 * \class Person
 * \brief Base class representing a person in the system
 * 
 * It is the parent class for Student and Teacher. 
 * Stores common attributes: unique ID, full name, phone number, and email.
 * Has a virtual destructor for correct memory management of derived classes.
 */
class Person {
    static unsigned int nextId; ///< Static counter for generating unique IDs

    unsigned int id; ///< Unique person ID
    std::string firstName; ///< First name
    std::string lastName; ///< Last name
    std::string middleName; ///< Middle name
    std::string phoneNumber; ///< Phone number
    std::string email; ///< Email address

    public:
    /**
     * \brief Default constructor
     * 
     * Initializes the object with empty strings and sets ID to 0.
     */
    Person();

    /**
     * \brief Parameterized constructor
     * 
     * Initializes fields using setters and assigns a unique ID from the static counter.
     * 
     * \param firstName First name
     * \param lastName Last name
     * \param middleName Middle name
     * \param phoneNumber Phone number
     * \param email Email address
     * \throws MyException If any of the provided data (except middle name) fails validation
     */
    Person(const std::string& firstName, const std::string& lastName, const std::string& middleName,
            const std::string& phoneNumber, const std::string& email);

    /**
     * \brief Virtual default destructor
     * 
     * Ensures correct cleanup when deleting derived class objects via a base class pointer.
     */
    virtual ~Person() = default;

    /**
     * \brief Gets the unique identifier
     * \return Current person ID
     */
    unsigned int getId() const;

    /**
     * \brief Gets the first name
     * \return Reference to the first name string
     */
    const std::string& getFirstName() const;

    /**
     * \brief Gets the last name
     * \return Reference to the last name string
     */
    const std::string& getLastName() const;

    /**
     * \brief Gets the middle name
     * \return Reference to the middle name string
     */
    const std::string& getMiddleName() const;

    /**
     * \brief Gets the phone number
     * \return Reference to the phone number string
     */
    const std::string& getPhoneNumber() const;

    /**
     * \brief Gets the email address
     * \return Reference to the email string
     */
    const std::string& getEmail() const;

    /**
     * \brief Gets the full name
     * 
     * Forms and returns a string in "First Last [Middle]" format (middle name is added if not empty).
     * \return String with the full name
     */
    std::string getFullName() const;
    
    /**
     * \brief Sets the unique identifier
     * \param id New identifier
     * \throws MyException if id is equal to 0
     */
    void setId(unsigned int id);

    /**
     * \brief Sets the first name
     * \param firstName New first name
     * \throws MyException if the string is empty
     */
    void setFirstName(const std::string& firstName);

    /**
     * \brief Sets the last name
     * \param lastName New last name
     * \throws MyException if the string is empty
     */
    void setLastName(const std::string& lastName);

    /**
     * \brief Sets the middle name
     * \param middleName New middle name (can be empty)
     */
    void setMiddleName(const std::string& middleName);

    /**
     * \brief Sets the phone number
     * 
     * Performs strict validation:
     * length from 7 to 20 characters,
     * only digits, '+', '-', spaces, and brackets are allowed,
     * '+' can only be at the beginning of the string.
     * 
     * \param phoneNumber New phone number
     * \throws MyException if the number does not match validation rules
     */
    void setPhoneNumber(const std::string& phoneNumber);

    /**
     * \brief Sets the email address
     * 
     * Performs strict validation:
     * must contain '@' and '.',
     * '@' and '.' cannot be at the beginning or end of the string,
     * there must be at least one character between '@' and '.'.
     * 
     * \param email New email address
     * \throws MyException if the email does not match validation rules
     */
    void setEmail(const std::string& email);
};