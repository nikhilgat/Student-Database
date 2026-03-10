/**
 * @file Student.h
 * @brief Class representing a student in the database
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef STUDENT_H_
#define STUDENT_H_
#include <string>
#include <vector>
#include "Enrollment.h"
#include "Address.h"
#include "boost/date_time/gregorian/gregorian.hpp"
#include <iostream>

/**
 * @class Student
 * @brief Represents a student with personal data and course enrollments
 * 
 * Student stores personal information, address, and tracks course enrollments.
 * Each student is assigned a unique matrikel number automatically upon creation.
 */
class Student {
private:
	/** @brief Static counter for generating unique matrikel numbers */
	static unsigned int nextMatrikelNumber;
	
	/** @brief Student's unique matrikel number */
	unsigned int matrikelNumber;
	
	/** @brief Student's first name */
	std::string firstName;
	
	/** @brief Student's last name */
	std::string lastName;
	
	/** @brief Student's date of birth */
	boost::gregorian::date dateOfBirth;
	
	/** @brief List of course enrollments */
	std::vector<Enrollment> enrollments;
	
	/** @brief Student's address (immutable value object) */
	Address address;
	
public:
	/**
	 * @brief Constructor for Student
	 * @param firstName Student's first name
	 * @param lastName Student's last name
	 * @param dateOfBirth Student's date of birth
	 * @param address Student's address
	 */
	Student(std::string firstName, std::string lastName,
			boost::gregorian::date dateOfBirth, Address address);

	/**
	 * @brief Get the matrikel number
	 * @return Student's unique matrikel number
	 */
	unsigned int getMatrikelNumber() const;

	/**
	 * @brief Set the next matrikel number (for database restoration)
	 * @param value New value for nextMatrikelNumber
	 */
	static void setNextMatrikelNumber(unsigned int value);

	/**
	 * @brief Get the first name
	 * @return Student's first name
	 */
	std::string getFirstName() const;

	/**
	 * @brief Get the last name
	 * @return Student's last name
	 */
	std::string getLastName() const;

	/**
	 * @brief Get the date of birth
	 * @return Student's date of birth
	 */
	boost::gregorian::date getDateOfBirth() const;

	/**
	 * @brief Add an enrollment to the student's record
	 * @param enrollment Enrollment to add
	 */
	void addEnrollment(const Enrollment &enrollment);

	/**
	 * @brief Get all enrollments
	 * @return Reference to vector of enrollments
	 */
	const std::vector<Enrollment>& getEnrollments() const;

	/**
	 * @brief Get the student's address
	 * @return Reference to address
	 */
	const Address& getAddress() const;

	/**
	 * @brief Update the first name
	 * @param firstName New first name
	 */
	void updateFirstName(const std::string &firstName);

	/**
	 * @brief Update the last name
	 * @param lastName New last name
	 */
	void updateLastName(const std::string &lastName);

	/**
	 * @brief Update the date of birth
	 * @param dateOfBirth New date of birth
	 */
	void updateDateOfBirth(const boost::gregorian::date &dateOfBirth);

	/**
	 * @brief Update the address (creates new Address object due to immutability)
	 * @param address New address
	 */
	void updateAddress(const Address& address);

	/**
	 * @brief Set grade for a specific enrollment
	 * @param index Index of enrollment in the vector
	 * @param grade Grade value to set
	 */
	void setEnrollmentGrade(int index, float grade);

	/**
	 * @brief Remove an enrollment
	 * @param index Index of enrollment to remove
	 */
	void removeEnrollment(int index);

	/**
	 * @brief Write student data to output stream
	 * @param out Output stream to write to
	 */
	void write(std::ostream &out) const;
};

#endif /* STUDENT_H_ */
