/**
 * @mainpage Lab 3: Student Database System
 * 
 * A comprehensive student database management system with course management, file persistence, and network-based test data generation.
 */

/**
 * @file main.cpp
 * @brief Main entry point for the student database application
 * @author nikhi
 * @date 8 Jan 2026
 */

#include <iostream>
#include "StudentDb.h"
#include "SimpleUI.h"

using namespace std;

/**
 * @brief Main entry point
 * @return Exit code (0 for success)
 */
int main() {
	cout << "Lab3_StudentDB_NikhilGatla started." << endl << endl;

	// Create the student database
	StudentDb database;

	// Create the user interface with the database
	SimpleUI ui(database);

	// Run the interactive menu
	ui.run();

	cout << "\nProgram terminated." << endl;
	return 0;
}
