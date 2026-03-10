/**
 * @file Student.cpp
 * @brief Implementation of Student class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "Student.h"

using namespace std;

// Initialize static counter starting at 100000
unsigned int Student::nextMatrikelNumber = 100000;

Student::Student(std::string firstName, std::string lastName,
		boost::gregorian::date dateOfBirth, Address address) :
		matrikelNumber(nextMatrikelNumber), firstName(firstName), lastName(
				lastName), dateOfBirth(dateOfBirth), enrollments(), address(
				address) {
	nextMatrikelNumber++;
}

std::string Student::getFirstName() const {
	return firstName;
}

std::string Student::getLastName() const {
	return lastName;
}

boost::gregorian::date Student::getDateOfBirth() const {
	return dateOfBirth;
}

unsigned int Student::getMatrikelNumber() const {
	return matrikelNumber;
}

void Student::setNextMatrikelNumber(unsigned int value) {
	nextMatrikelNumber = value;
}

void Student::addEnrollment(const Enrollment &enrollment) {
	enrollments.push_back(enrollment);
}

const std::vector<Enrollment>& Student::getEnrollments() const {
	return enrollments;
}

const Address& Student::getAddress() const {
	return address;
}

void Student::updateFirstName(const std::string &firstName) {
	this->firstName = firstName;
}

void Student::updateLastName(const std::string &lastName) {
	this->lastName = lastName;
}

void Student::updateDateOfBirth(const boost::gregorian::date &dateOfBirth) {
	this->dateOfBirth = dateOfBirth;
}

void Student::updateAddress(const Address &address) {
	this->address = address;
}

void Student::setEnrollmentGrade(int index, float grade) {
	if (index >= 0 && index < static_cast<int>(enrollments.size())) {
		enrollments[index].setGrade(grade);
	}
}

void Student::removeEnrollment(int index) {
	if (index >= 0 && index < static_cast<int>(enrollments.size())) {
		enrollments.erase(enrollments.begin() + index);
	}
}

void Student::write(std::ostream &out) const {
	const Address &address = getAddress();
	out << getMatrikelNumber() << ";" << getFirstName() << ";" << getLastName()
			<< ";" << dateOfBirth.day() << "."
			<< static_cast<int>(dateOfBirth.month()) << "."
			<< dateOfBirth.year() << ";" << address.getStreet() << ";"
			<< address.getPostalCode() << ";" << address.getCityName() << ";"
			<< address.getAdditionalInfo() << endl;
}
