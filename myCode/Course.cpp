/**
 * @file Course.cpp
 * @brief Implementation of Course class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "Course.h"

using namespace std;

// Initialize static major mapping
std::map<unsigned char, std::string> Course::majorById = {
		{ 'A', "Automation" }, 
		{ 'E', "Embedded" }, 
		{ 'C', "Communication" }, 
		{ 'P', "Power" } 
};

Course::Course(unsigned int courseKey, std::string title, unsigned char major,
		float creditPoints) :
		courseKey(courseKey), title(title), major(major), creditPoints(
				creditPoints) {
}

Course::~Course() {
}

unsigned int Course::getCourseKey() const {
	return courseKey;
}

std::string Course::getTitle() const {
	return title;
}

std::string Course::getMajor() const {
	return majorById[major];
}

float Course::getCreditPoints() const {
	return creditPoints;
}

void Course::write(std::ostream &out) {
	out << getCourseKey() << ";" << getTitle() << ";" << getMajor() << ";"
			<< getCreditPoints();
}
