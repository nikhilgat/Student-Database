/**
 * @file Enrollment.cpp
 * @brief Implementation of Enrollment class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "Enrollment.h"

using namespace std;

Enrollment::Enrollment(string semester, Course *course) :
		grade(0), semester(semester), course(course) {
}

void Enrollment::setGrade(float newGrade) {
	this->grade = newGrade;
}

float Enrollment::getGrade() const {
	return grade;
}

std::string Enrollment::getSemester() const {
	return semester;
}

const Course* Enrollment::getCourse() const {
	return course;
}

void Enrollment::write(std::ostream& out, unsigned int matrikelNumber) const {
    out << matrikelNumber << ";"
        << course->getCourseKey() << ";"
        << semester << ";"
        << grade << std::endl;
}
