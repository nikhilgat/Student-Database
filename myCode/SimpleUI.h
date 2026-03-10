/**
 * @file SimpleUI.h
 * @brief User interface for the student database system
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef SIMPLEUI_H_
#define SIMPLEUI_H_
#include "StudentDb.h"
#include "WeeklyCourse.h"
#include "BlockCourse.h"
#include <iostream>
#include <sstream>
#include <memory>
#include <fstream>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/connect.hpp>
#include <boost/json.hpp>

/**
 * @class SimpleUI
 * @brief Provides console-based user interface for database operations
 * 
 * SimpleUI implements both View and Controller in the MVC pattern,
 * providing menu-driven interaction with the StudentDb model.
 * All user I/O must be handled here - no cin/cout in other classes.
 */
class SimpleUI {
private:
	/** @brief Reference to the database being managed */
	StudentDb &db;

	/**
	 * @brief Add a new course (weekly or block) to the database
	 */
	void addNewCourse();
	
	/**
	 * @brief List all courses in the database
	 */
	void listCourses();
	
	/**
	 * @brief Add a new student to the database
	 */
	void addNewStudent();
	
	/**
	 * @brief Add an enrollment linking a student to a course
	 */
	void addEnrollment();
	
	/**
	 * @brief Print detailed information about a student
	 */
	void printStudent();
	
	/**
	 * @brief Search for students by name
	 */
	void searchStudent();
	
	/**
	 * @brief Update student information
	 */
	void updateStudent();

	/**
	 * @brief Helper method to update a student's first name
	 * @param student Pointer to student to update
	 */
	void updateFirstName(Student *student);
	
	/**
	 * @brief Helper method to update a student's last name
	 * @param student Pointer to student to update
	 */
	void updateLastName(Student *student);
	
	/**
	 * @brief Helper method to update a student's date of birth
	 * @param student Pointer to student to update
	 */
	void updateDateOfBirth(Student *student);
	
	/**
	 * @brief Helper method to update a student's address
	 * @param student Pointer to student to update
	 */
	void updateAddress(Student *student);
	
	/**
	 * @brief Helper method to update a student's enrollments
	 * @param student Pointer to student to update
	 */
	void updateEnrollments(Student *student);

	/**
	 * @brief Write database to a file
	 */
	void writeToFile();
	
	/**
	 * @brief Read database from a file
	 */
	void readFromFile();

	/**
	 * @brief Generate students from network server
	 * Connects to remote server, receives JSON data, parses and creates students
	 */
	void generateStudentsFromServer();
	
public:
	/**
	 * @brief Constructor for SimpleUI
	 * @param db Reference to the StudentDb to manage
	 */
	SimpleUI(StudentDb &db);

	/**
	 * @brief Run the main menu loop
	 */
	void run();
};

#endif /* SIMPLEUI_H_ */
