#pragma once
#include <string>
#include <stdexcept>

/**
 * \file my_exception.h
 * \brief Declaration of the custom exception class
 * 
 * Contains the definition of MyException, used for error handling.
 */

/**
 * \class MyException
 * \brief Custom exception class for the gradebook
 * 
 * Inherits from std::exception to provide standard C++ error handling.
 * Stores a descriptive error message and returns it using the what() method.
 */
class MyException : public std::exception {
private:
    std::string message; ///< The descriptive error message

public:
    /**
     * \brief Constructor
     * 
     * Initializes the exception with a specific error message.
     * \param msg The error message to store
     */
    MyException(const std::string& msg) : message(msg) {}

    /**
     * \brief Gets the error message
     * 
     * Overrides the base std::exception::what() method. 
     * Guaranteed not to throw exceptions.
     * \return C-string representation of the error message
     */
    const char* what() const noexcept override {
        return message.c_str();
    }
};