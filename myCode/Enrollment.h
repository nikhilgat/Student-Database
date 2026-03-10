/**
 * @file Enrollment.h
 * @brief Class representing a student's enrollment in a course
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef ENROLLMENT_H_
#define ENROLLMENT_H_
#include <string>
#include "Course.h"
#include <iostream>

/**
 * @class Enrollment
 * @brief Represents a student's enrollment in a specific course
 * 
 * Enrollment links a student to a course for a particular semester,
 * and stores the grade achieved (0.0 if not yet graded).
 */
class Enrollment {
private:
	/** @brief Grade achieved (0.0 if not graded yet) */
	float grade;
	
	/** @brief Semester identifier (e.g., "WS2024") */
	std::string semester;
	
	/** @brief Pointer to the enrolled course */
	Course *course;

public:
	/**
	 * @brief Constructor for Enrollment
	 * @param semester Semester identifier
	 * @param course Pointer to the course
	 */
	Enrollment(std::string semester, Course *course);

	/**
	 * @brief Set or update the grade
	 * @param newGrade Grade value to set
	 */
	void setGrade(float newGrade);

	/**
	 * @brief Get the current grade
	 * @return Grade value (0.0 if not graded)
	 */
	float getGrade() const;

	/**
	 * @brief Get the semester
	 * @return Semester identifier
	 */
	std::string getSemester() const;

	/**
	 * @brief Get the enrolled course
	 * @return Pointer to the course
	 */
	const Course* getCourse() const;

	/**
	 * @brief Write enrollment data to output stream
	 * @param out Output stream to write to
	 * @param matrikelNumber Student's matrikel number (enrollment links student to course)
	 */
	void write(std::ostream& out, unsigned int matrikelNumber) const;
};

#endif /* ENROLLMENT_H_ */
