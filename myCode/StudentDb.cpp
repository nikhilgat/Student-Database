/**
 * @file StudentDb.cpp
 * @brief Implementation of StudentDb class methods
 * @author nikhi
 * @date 8 Jan 2026
 * 
 * This file implements the database operations for managing students and courses,
 * including persistence (read/write to files).
 */

#include "StudentDb.h"

using namespace std;

StudentDb::StudentDb() {
}

void StudentDb::addCourse(unique_ptr<Course> course) {
	unsigned int key = course->getCourseKey();
	courses[key] = move(course);
}

void StudentDb::listCourses() const {
	// Empty implementation - functionality moved to SimpleUI
}

void StudentDb::addStudent(const Student &student) {
	students.emplace(student.getMatrikelNumber(), student);
}

bool StudentDb::addEnrollment(unsigned int matrikelNumber,
		unsigned int courseKey, const string &semester) {
	// Find student
	auto studentsIt = students.find(matrikelNumber);
	if (studentsIt == students.end()) {
		return false;
	}
	Student &student = studentsIt->second;

	// Find course
	auto courseIt = courses.find(courseKey);
	if (courseIt == courses.end()) {
		return false;
	}
	Course *coursePtr = courseIt->second.get();

	// Create and add enrollment
	Enrollment enrollment(semester, coursePtr);
	student.addEnrollment(enrollment);

	return true;
}

void StudentDb::printStudent(unsigned int matrikelNumber) const {
	// Empty implementation - functionality moved to SimpleUI
}

void StudentDb::searchStudentByName(const string &substring) const {
	// Empty implementation - functionality moved to SimpleUI
}

const std::map<unsigned int, Student>& StudentDb::getStudents() const {
	return students;
}

const std::map<unsigned int, std::unique_ptr<Course>>& StudentDb::getCourses() const {
	return courses;
}

Student* StudentDb::getStudent(unsigned int matrikelNumber) {
	auto it = students.find(matrikelNumber);
	if (it != students.end()) {
		return &(it->second);
	}
	return nullptr;
}

void StudentDb::write(std::ostream &out) const {
	// Write courses section
	out << courses.size() << endl;
	for (const auto &course_pair : courses) {
		course_pair.second->write(out);
	}
	
	// Write students section
	out << students.size() << endl;
	for (const auto &student_pair : students) {
		student_pair.second.write(out);
	}
	
	// Write enrollments section
	int totalEnrollments = 0;
	for (const auto &student_pair : students) {
		totalEnrollments += student_pair.second.getEnrollments().size();
	}
	out << totalEnrollments << endl;
	for (const auto &student_pair : students) {
		unsigned int matrikelNumber = student_pair.first;
		const vector<Enrollment> &enrollments =
				student_pair.second.getEnrollments();
		for (const auto &enrollment : enrollments) {
			enrollment.write(out, matrikelNumber);
		}
	}
}

void StudentDb::read(std::istream &in) {
	// Clear existing data
	courses.clear();
	students.clear();

	// Read courses section
	int courseCount;
	in >> courseCount;
	in.ignore();

	for (int i = 0; i < courseCount; i++) {
		string line;
		getline(in, line);
		stringstream ss(line);

		char type;
		ss >> type;
		ss.ignore();

		// Parse common course data
		unsigned int courseKey;
		string title, majorStr;
		float creditPoints;

		ss >> courseKey;
		ss.ignore();
		getline(ss, title, ';');
		getline(ss, majorStr, ';');
		ss >> creditPoints;
		ss.ignore();

		unsigned char major = majorStr[0];

		// Parse and create course based on type
		if (type == 'W' || type == 'w') {
			// Weekly course
			int daynum;
			string startTimestr;
			string endTimestr;

			ss >> daynum;
			ss.ignore();

			getline(ss, startTimestr, ';');
			getline(ss, endTimestr);
			boost::date_time::weekdays dayOfWeek =
					static_cast<boost::date_time::weekdays>(daynum);

			// Parse times
			int startHours, startMins, endHours, endMins;
			char colon;
			stringstream startss(startTimestr);
			startss >> startHours >> colon >> startMins;

			stringstream endss(endTimestr);
			endss >> endHours >> colon >> endMins;

			boost::posix_time::time_duration startTime(startHours, startMins, 0);
			boost::posix_time::time_duration endTime(endHours, endMins, 0);

			auto course = make_unique<WeeklyCourse>(courseKey, title, major,
					creditPoints, dayOfWeek, startTime, endTime);

			addCourse(move(course));
		} else if (type == 'B' || type == 'b') {
			// Block course
			string startDatestr;
			string endDatestr;
			string startTimestr;
			string endTimestr;

			getline(ss, startDatestr, ';');
			getline(ss, endDatestr, ';');
			getline(ss, startTimestr, ';');
			getline(ss, endTimestr);

			// Parse times
			int startHours, startMins, endHours, endMins;
			char colon;

			stringstream startss(startTimestr);
			startss >> startHours >> colon >> startMins;

			stringstream endss(endTimestr);
			endss >> endHours >> colon >> endMins;

			boost::posix_time::time_duration startTime(startHours, startMins, 0);
			boost::posix_time::time_duration endTime(endHours, endMins, 0);

			// Parse dates
			int startday, startmonth, startyear, endday, endmonth, endyear;
			char dot;

			stringstream startdt(startDatestr);
			startdt >> startday >> dot >> startmonth >> dot >> startyear;

			stringstream enddt(endDatestr);
			enddt >> endday >> dot >> endmonth >> dot >> endyear;

			boost::gregorian::date startDate(startyear, startmonth, startday);
			boost::gregorian::date endDate(endyear, endmonth, endday);

			auto course = make_unique<BlockCourse>(courseKey, title, major,
					creditPoints, startDate, endDate, startTime, endTime);
			addCourse(move(course));
		}
	}

	// Read students section
	int studentCount;
	in >> studentCount;
	in.ignore();

	for (int i = 0; i < studentCount; i++) {
		string line;
		getline(in, line);
		stringstream ss(line);

		unsigned int matrikelNumber;
		string firstName, lastName, dobStr;
		string street, cityName, additionalInfo;
		unsigned short postalCode;

		// Parse student data
		ss >> matrikelNumber;
		ss.ignore();
		getline(ss, firstName, ';');
		getline(ss, lastName, ';');
		getline(ss, dobStr, ';');

		// Parse address data
		getline(ss, street, ';');
		ss >> postalCode;
		ss.ignore();
		getline(ss, cityName, ';');
		getline(ss, additionalInfo);

		// Parse date of birth
		int day, month, year;
		char dot;
		stringstream dobSS(dobStr);
		dobSS >> day >> dot >> month >> dot >> year;
		boost::gregorian::date dateOfBirth(year, month, day);

		// Create and add student
		Address address(street, postalCode, cityName, additionalInfo);
		Student student(firstName, lastName, dateOfBirth, address);

		addStudent(student);
	}
	
	// Read enrollments section
	int enrollmentCount;
	in >> enrollmentCount;
	in.ignore();

	for (int i = 0; i < enrollmentCount; i++) {
		string line;
		getline(in, line);
		stringstream ss(line);

		unsigned int matrikelNumber, courseKey;
		string semester;
		float grade;

		// Parse enrollment data
		ss >> matrikelNumber;
		ss.ignore();
		ss >> courseKey;
		ss.ignore();
		getline(ss, semester, ';');
		ss >> grade;

		// Add enrollment and set grade
		addEnrollment(matrikelNumber, courseKey, semester);

		Student *student = getStudent(matrikelNumber);
		if (student) {
			const vector<Enrollment> &enrollments = student->getEnrollments();
			int lastIndex = enrollments.size() - 1;
			student->setEnrollmentGrade(lastIndex, grade);
		}
	}
	
	// Update nextMatrikelNumber to avoid conflicts
	if (!students.empty()) {
		unsigned int maxMatrikel = 0;
		for (const auto &pair : students) {
			if (pair.first > maxMatrikel) {
				maxMatrikel = pair.first;
			}
		}
		Student::setNextMatrikelNumber(maxMatrikel + 1);
	}
}
