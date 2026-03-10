/**
 * @file Course.h
 * @brief Abstract base class for all course types
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef COURSE_H_
#define COURSE_H_
#include <map>
#include <string>
#include <iostream>

/**
 * @class Course
 * @brief Abstract base class representing a course in the student database
 * 
 * Course is an abstract class that defines common properties and methods
 * for all types of courses. It stores the major as a char internally but
 * provides string access through getMajor() for encapsulation.
 */
class Course {
private:
	/** @brief Static map converting major character codes to full names */
	static std::map<unsigned char, std::string> majorById;
	
protected:
	/** @brief Unique identifier for the course */
	unsigned int courseKey;
	
	/** @brief Title/name of the course */
	std::string title;
	
	/** @brief Major code (A=Automation, E=Embedded, C=Communication, P=Power) */
	unsigned char major;
	
	/** @brief Credit points awarded for completing the course */
	float creditPoints;
	
public:
	/**
	 * @brief Constructor for Course
	 * @param courseKey Unique course identifier
	 * @param title Course title
	 * @param major Major code character
	 * @param creditPoints Credit points for the course
	 */
	Course(unsigned int courseKey, std::string title, unsigned char major,
			float creditPoints);

	/**
	 * @brief Virtual destructor (pure virtual, making Course abstract)
	 */
	virtual ~Course() = 0;

	/**
	 * @brief Get the course key
	 * @return Unique course identifier
	 */
	unsigned int getCourseKey() const;
	
	/**
	 * @brief Get the course title
	 * @return Course title string
	 */
	std::string getTitle() const;
	
	/**
	 * @brief Get the major as a string
	 * @return Full major name (e.g., "Automation")
	 */
	std::string getMajor() const;
	
	/**
	 * @brief Get the credit points
	 * @return Credit points value
	 */
	float getCreditPoints() const;
	
	/**
	 * @brief Write course data to output stream (virtual for polymorphism)
	 * @param out Output stream to write to
	 */
	virtual void write(std::ostream& out);
};

#endif /* COURSE_H_ */
