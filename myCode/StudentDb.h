/**
 * @file StudentDb.h
 * @brief Main database class for managing students and courses
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef STUDENTDB_H_
#define STUDENTDB_H_
#include <map>
#include <memory>
#include <vector>
#include <sstream>
#include "Student.h"
#include "Course.h"
#include "WeeklyCourse.h"
#include "BlockCourse.h"
#include "Enrollment.h"
#include <iostream>
#include "boost/date_time/posix_time/posix_time.hpp"

/**
 * @class StudentDb
 * @brief Central database managing students, courses, and enrollments
 * 
 * StudentDb is the model in the MVC pattern, storing all courses and students.
 * It provides methods for adding, retrieving, and persisting data.
 */
class StudentDb {
private:
	/** @brief Map of students indexed by matrikel number */
	std::map<unsigned int, Student> students;
	
	/** @brief Map of courses indexed by course key (using unique_ptr for polymorphism) */
	std::map<unsigned int, std::unique_ptr<Course>> courses;

public:
	/**
	 * @brief Default constructor
	 */
	StudentDb();

	/**
	 * @brief Get all students
	 * @return Reference to students map
	 */
	const std::map<unsigned int, Student>& getStudents() const;

	/**
	 * @brief Get all courses
	 * @return Reference to courses map
	 */
	const std::map<unsigned int, std::unique_ptr<Course>>& getCourses() const;

	/**
	 * @brief Add a course to the database
	 * @param course Unique pointer to course (ownership transferred)
	 */
	void addCourse(std::unique_ptr<Course> course);

	/**
	 * @brief List all courses (unused in current implementation)
	 */
	void listCourses() const;

	/**
	 * @brief Add a student to the database
	 * @param student Student object to add
	 */
	void addStudent(const Student &student);

	/**
	 * @brief Add an enrollment linking a student to a course
	 * @param matrikelNumber Student's matrikel number
	 * @param courseKey Course key
	 * @param semester Semester identifier
	 * @return true if successful, false if student or course not found
	 */
	bool addEnrollment(unsigned int matrikelNumber, unsigned int courseKey,
			const std::string &semester);

	/**
	 * @brief Print student details (unused in current implementation)
	 * @param matrikelNumber Student's matrikel number
	 */
	void printStudent(unsigned int matrikelNumber) const;

	/**
	 * @brief Search students by name substring (unused in current implementation)
	 * @param substring Search string
	 */
	void searchStudentByName(const std::string &substring) const;

	/**
	 * @brief Get pointer to a specific student
	 * @param matrikelNumber Student's matrikel number
	 * @return Pointer to student, or nullptr if not found
	 */
	Student* getStudent(unsigned int matrikelNumber);

	/**
	 * @brief Write entire database to output stream
	 * @param out Output stream to write to
	 */
	void write(std::ostream& out) const;

	/**
	 * @brief Read entire database from input stream
	 * @param in Input stream to read from
	 */
	void read(std::istream& in);
};

#endif /* STUDENTDB_H_ */
