/**
 * @file SimpleUI.cpp
 * @brief Implementation of SimpleUI class methods
 * @author nikhi
 * @date 8 Jan 2026
 * 
 * This file implements the user interface for the student database system,
 * including menu handling, data input/output, file persistence, and network
 * operations for generating test data from a remote server.
 */

#include "SimpleUI.h"

using namespace std;

void SimpleUI::addNewCourse() {
	char courseType;
	cout << "Weekly Course (W) or Block Course (B) " << endl;
	cin >> courseType;
	unsigned int courseKey;
	string title;
	unsigned char major;
	float creditPoints;

	cout << "Enter the Course Key " << endl;
	cin >> courseKey;
	cin.ignore();
	cout << "Enter the Course Title " << endl;
	getline(cin, title);
	cout << "Enter the Major (A/E/C/P)" << endl;
	cin >> major;
	if (major == 'A' || major == 'a') {
		major = 'A';
	} else if (major == 'E' || major == 'e') {
		major = 'E';
	} else if (major == 'C' || major == 'c') {
		major = 'C';
	} else if (major == 'P' || major == 'p') {
		major = 'P';
	}
	cout << "Enter credit points: ";
	cin >> creditPoints;

	if (courseType == 'W' || courseType == 'w') {

		string starttimeStr;
		cout << "Enter start time (HH:MM): ";
		cin >> starttimeStr;
		int hours1, minutes1;
		char colon1;
		stringstream sss(starttimeStr);
		sss >> hours1 >> colon1 >> minutes1;
		boost::posix_time::time_duration startTime(hours1, minutes1, 0);

		string endtimeStr;
		cout << "Enter end time (HH:MM): ";
		cin >> endtimeStr;
		int hours2, minutes2;
		char colon2;
		stringstream sse(endtimeStr);
		sse >> hours2 >> colon2 >> minutes2;
		boost::posix_time::time_duration endTime(hours2, minutes2, 0);

		string dayName;
		cout << "Enter day (Monday/Tuesday/.../Sunday): ";
		cin >> dayName;

		boost::date_time::weekdays dayOfWeek;
		if (dayName == "Monday")
			dayOfWeek = boost::date_time::Monday;
		else if (dayName == "Tuesday")
			dayOfWeek = boost::date_time::Tuesday;
		else if (dayName == "Wednesday")
			dayOfWeek = boost::date_time::Wednesday;
		else if (dayName == "Thursday")
			dayOfWeek = boost::date_time::Thursday;
		else if (dayName == "Friday")
			dayOfWeek = boost::date_time::Friday;
		else if (dayName == "Saturday")
			dayOfWeek = boost::date_time::Saturday;
		else if (dayName == "Sunday")
			dayOfWeek = boost::date_time::Sunday;

		auto course = make_unique<WeeklyCourse>(courseKey, title, major,
				creditPoints, dayOfWeek, startTime, endTime);

		db.addCourse(move(course));

	} else if (courseType == 'B' || courseType == 'b') {
		string startdatestr;
		cout << "Enter the start date (DD.MM.YYYY): " << endl;
		cin >> startdatestr;
		int day1, month1, year1;
		char dot1, dot2;
		stringstream ssstartdate(startdatestr);
		ssstartdate >> day1 >> dot1 >> month1 >> dot2 >> year1;

		boost::gregorian::date startDate(year1, month1, day1);

		string enddatestr;
		cout << "Enter the end date (DD.MM.YYYY): " << endl;
		cin >> enddatestr;
		int day2, month2, year2;
		stringstream ssenddate(enddatestr);
		ssenddate >> day2 >> dot1 >> month2 >> dot2 >> year2;

		boost::gregorian::date endDate(year2, month2, day2);

		string starttimeStr;
		cout << "Enter start time (HH:MM): ";
		cin >> starttimeStr;
		int hours1, minutes1;
		char colon;
		stringstream sss(starttimeStr);
		sss >> hours1 >> colon >> minutes1;

		boost::posix_time::time_duration startTime(hours1, minutes1, 0);
		string endtimeStr;
		cout << "Enter end time (HH:MM): ";
		cin >> endtimeStr;
		int hours2, minutes2;
		stringstream sse(endtimeStr);
		sse >> hours2 >> colon >> minutes2;

		boost::posix_time::time_duration endTime(hours2, minutes2, 0);

		auto course = std::make_unique<BlockCourse>(courseKey, title, major,
				creditPoints, startDate, endDate, startTime, endTime);

		db.addCourse(std::move(course));

	} else {
		cout << "Invalid course type!" << endl;
		return;
	}

}

void SimpleUI::listCourses() {

	const auto &courses = db.getCourses();

	if (courses.empty()) {
		cout << "No courses in database." << endl;
		return;
	}

	cout << "\n=== Course List ===" << endl;
	for (const auto &pair : courses) {
		Course *course = pair.second.get();

		cout << "\nCourse " << course->getCourseKey() << ": ";
		cout << course->getTitle() << " (" << course->getMajor() << ")" << endl;
		cout << "  Credits: " << course->getCreditPoints() << endl;

		WeeklyCourse *weekly = dynamic_cast<WeeklyCourse*>(course);
		if (weekly != nullptr) {
			cout << "  Type: Weekly" << endl;

			string dayNames[] = { "Sunday", "Monday", "Tuesday", "Wednesday",
					"Thursday", "Friday", "Saturday" };
			int dayNum = static_cast<int>(weekly->getDayOfWeek());
			cout << "  Day: " << dayNames[dayNum] << endl;
			cout << "  Time: " << weekly->getStartTime() << " - "
					<< weekly->getEndTime() << endl;
		} else {
			BlockCourse *block = dynamic_cast<BlockCourse*>(course);
			cout << "  Type: Block" << endl;
			cout << "  Dates: " << block->getStartDate() << " to "
					<< block->getEndDate() << endl;
			cout << "  Time: " << block->getStartTime() << " - "
					<< block->getEndTime() << endl;
		}
	}
	cout << endl;
}

void SimpleUI::addNewStudent() {
	string firstName;
	string lastName;
	string dateOfBirthStr;

	cout << "\n=== Add New Student ===" << endl;

	cout << "Enter first name: ";
	cin >> firstName;

	cout << "Enter last name: ";
	cin >> lastName;

	cout << "Enter date of birth (DD.MM.YYYY): ";
	cin >> dateOfBirthStr;

	// Parse date
	int day, month, year;
	char dot1, dot2;
	stringstream ss(dateOfBirthStr);
	ss >> day >> dot1 >> month >> dot2 >> year;
	boost::gregorian::date dateOfBirth(year, month, day);

	// Get address info - use getline for multi-word input!
	cin.ignore();  // Clear newline before getline!

	string street;
	cout << "Enter street: ";
	getline(cin, street);

	unsigned short postalCode;
	cout << "Enter postal code: ";
	cin >> postalCode;

	cin.ignore();  // Clear newline again

	string cityName;
	cout << "Enter city name: ";
	getline(cin, cityName);

	string additionalInfo;
	cout << "Enter additional info (or press Enter to skip): ";
	getline(cin, additionalInfo);

	// Create objects
	Address address(street, postalCode, cityName, additionalInfo);
	Student student(firstName, lastName, dateOfBirth, address);

	// Add to database
	db.addStudent(student);

	cout << "\nStudent added successfully!" << endl;
	cout << "Assigned Matrikel Number: " << student.getMatrikelNumber() << endl;
}

void SimpleUI::addEnrollment() {
	unsigned int matrikelNumber;
	unsigned int courseKey;
	string semester;

	cout << "\n=== Add Enrollment ===" << endl;
	cout << "Enter student matrikel number: ";
	cin >> matrikelNumber;

	cout << "Enter course key: ";
	cin >> courseKey;

	cout << "Enter semester (e.g., WS2024): ";
	cin >> semester;

	bool success = db.addEnrollment(matrikelNumber, courseKey, semester);

	if (success) {
		cout << "Enrollment added successfully!" << endl;
	} else {
		cout << "Error: Student or course not found!" << endl;
	}
}

void SimpleUI::printStudent() {
	unsigned int matrikelNumber;
	cout << "\n=== Print Student ===" << endl;
	cout << "Enter student matrikel number: ";
	cin >> matrikelNumber;

	Student *stud = db.getStudent(matrikelNumber);

	if (stud == nullptr) {
		cout << "Student not found!" << endl;
		return;
	}

	cout << "\n=== Student Information ===" << endl;
	cout << "Matrikel Number: " << stud->getMatrikelNumber() << endl;
	cout << "First Name: " << stud->getFirstName() << endl;
	cout << "Last Name: " << stud->getLastName() << endl;
	cout << "Date of Birth: " << stud->getDateOfBirth() << endl;

	cout << "\nAddress:" << endl;
	const Address &address = stud->getAddress();
	cout << "  Street: " << address.getStreet() << endl;
	cout << "  Postal Code: " << address.getPostalCode() << endl;
	cout << "  City: " << address.getCityName() << endl;
	if (!address.getAdditionalInfo().empty()) {
		cout << "  Additional: " << address.getAdditionalInfo() << endl;
	}

	cout << "\nEnrollments:" << endl;
	const std::vector<Enrollment> &enrollments = stud->getEnrollments();

	if (enrollments.empty()) {
		cout << "  No enrollments." << endl;
	} else {
		for (const auto &enrollment : enrollments) {
			const Course *course = enrollment.getCourse();
			cout << "  Course " << course->getCourseKey() << ": "
					<< course->getTitle() << " (" << course->getMajor() << ")"
					<< endl;
			cout << "    Semester: " << enrollment.getSemester() << endl;

			float grade = enrollment.getGrade();
			if (grade == 0.0) {
				cout << "    Grade: Not graded yet" << endl;
			} else {
				cout << "    Grade: " << grade << endl;
			}
		}
	}
	cout << endl;
}

void SimpleUI::searchStudent() {
	string searchTerm;
	cout << "\n=== Search Student ===" << endl;
	cout << "Enter search term: ";
	cin >> searchTerm;

	const auto &students = db.getStudents();
	int matchCount = 0;

	cout << "\nSearch Results:" << endl;

	for (const auto &pair : students) {
		const Student &student = pair.second;

		if (student.getFirstName().find(searchTerm) != std::string::npos
				|| student.getLastName().find(searchTerm)
						!= std::string::npos) {

			cout << "  " << student.getMatrikelNumber() << " - "
					<< student.getLastName() << ", " << student.getFirstName()
					<< endl;

			matchCount++;
		}
	}
	if (matchCount == 0) {
		cout << "  No students found." << endl;
	} else {
		cout << "\nFound " << matchCount << " student(s)." << endl;
	}
}

void SimpleUI::updateStudent() {
	unsigned int matrikelNumber;
	cout << "\n=== Update Student ===" << endl;
	cout << "Enter student matrikel number: ";
	cin >> matrikelNumber;

	Student *student = db.getStudent(matrikelNumber);
	if (student == nullptr) {
		cout << "Student not found!" << endl;
		return;
	}

	int choice;
	do {
		// Display current info
		cout << "\n=== Student: " << student->getFirstName() << " "
				<< student->getLastName() << " (" << matrikelNumber << ") ==="
				<< endl;

		// Show menu
		cout << "\nSelect property to update:" << endl;
		cout << "  1. First Name (current: " << student->getFirstName() << ")"
				<< endl;
		cout << "  2. Last Name (current: " << student->getLastName() << ")"
				<< endl;
		cout << "  3. Date of Birth (current: " << student->getDateOfBirth()
				<< ")" << endl;

		const Address &addr = student->getAddress();
		cout << "  4. Street (current: " << addr.getStreet() << ")" << endl;
		cout << "  5. Postal Code (current: " << addr.getPostalCode() << ")"
				<< endl;
		cout << "  6. City Name (current: " << addr.getCityName() << ")"
				<< endl;
		cout << "  7. Additional Info (current: " << addr.getAdditionalInfo()
				<< ")" << endl;

		cout << "  8. Enrollments" << endl;
		cout << "  0. Done updating" << endl;

		cout << "\nEnter choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			updateFirstName(student);
			break;
		case 2:
			updateLastName(student);
			break;
		case 3:
			updateDateOfBirth(student);
			break;
		case 4:
		case 5:
		case 6:
		case 7:
			updateAddress(student);
			break;
		case 8:
			updateEnrollments(student);
			break;
		case 0:
			cout << "Update complete." << endl;
			break;
		default:
			cout << "Invalid choice!" << endl;
		}
	} while (choice != 0);
}

void SimpleUI::updateFirstName(Student *student) {
	string newName;
	cout << "Enter new first name: ";
	cin >> newName;
	student->updateFirstName(newName);
	cout << "First name updated." << endl;
}

void SimpleUI::updateLastName(Student *student) {
	string newName;
	cout << "Enter new last name: ";
	cin >> newName;
	student->updateLastName(newName);
	cout << "Last name updated." << endl;
}

void SimpleUI::updateDateOfBirth(Student *student) {
	string dateStr;
	cout << "Enter new date of birth (DD.MM.YYYY): ";
	cin >> dateStr;

	int day, month, year;
	char dot1, dot2;
	stringstream ss(dateStr);
	ss >> day >> dot1 >> month >> dot2 >> year;

	boost::gregorian::date newDate(year, month, day);
	student->updateDateOfBirth(newDate);
	cout << "Date of birth updated." << endl;
}

void SimpleUI::updateAddress(Student *student) {
	cout << "\n=== Update Address ===" << endl;
	cout << "1. Update street" << endl;
	cout << "2. Update postal code" << endl;
	cout << "3. Update city" << endl;
	cout << "4. Update additional info" << endl;
	cout << "Enter choice: ";

	int choice;
	cin >> choice;

	// Get current address
	const Address &oldAddr = student->getAddress();

	// Copy current values
	string street = oldAddr.getStreet();
	unsigned short postalCode = oldAddr.getPostalCode();
	string city = oldAddr.getCityName();
	string additional = oldAddr.getAdditionalInfo();

	// Update the chosen field
	cin.ignore();
	switch (choice) {
	case 1:
		cout << "Enter new street: ";
		getline(cin, street);
		break;
	case 2:
		cout << "Enter new postal code: ";
		cin >> postalCode;
		break;
	case 3:
		cout << "Enter new city: ";
		getline(cin, city);
		break;
	case 4:
		cout << "Enter new additional info: ";
		getline(cin, additional);
		break;
	default:
		cout << "Invalid choice!" << endl;
		return;
	}

	// Create NEW address with updated value
	Address newAddr(street, postalCode, city, additional);
	student->updateAddress(newAddr);
	cout << "Address updated." << endl;
}

void SimpleUI::updateEnrollments(Student *student) {
	const vector<Enrollment> &enrollments = student->getEnrollments();

	if (enrollments.empty()) {
		cout << "No enrollments to update." << endl;
		return;
	}

	// Show enrollments
	cout << "\nEnrollments:" << endl;
	for (size_t i = 0; i < enrollments.size(); i++) {
		const Course *course = enrollments[i].getCourse();
		cout << "  " << i << ". " << course->getTitle() << " - "
				<< enrollments[i].getSemester();

		float grade = enrollments[i].getGrade();
		if (grade == 0.0) {
			cout << " (not graded)" << endl;
		} else {
			cout << " (grade: " << grade << ")" << endl;
		}
	}

	cout << "Enter enrollment number to update: ";
	int enrollIndex;
	cin >> enrollIndex;

	if (enrollIndex < 0
			|| enrollIndex >= static_cast<int>(enrollments.size())) {
		cout << "Invalid enrollment number!" << endl;
		return;
	}

	cout << "1. Set grade" << endl;
	cout << "2. Remove enrollment" << endl;
	cout << "Enter choice: ";
	int choice;
	cin >> choice;

	if (choice == 1) {
		float newGrade;
		cout << "Enter grade: ";
		cin >> newGrade;
		student->setEnrollmentGrade(enrollIndex, newGrade);
		cout << "Grade updated." << endl;
	} else if (choice == 2) {
		student->removeEnrollment(enrollIndex);
		cout << "Enrollment removed." << endl;
	} else {
		cout << "Invalid choice!" << endl;
	}
}

void SimpleUI::writeToFile() {
    string filename;
    cout << "\n=== Write Database to File ===" << endl;
    cout << "Enter filename: ";
    cin >> filename;

    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error: Could not open file for writing!" << endl;
        return;
    }

    db.write(outFile);
    outFile.close();

    cout << "Database written to " << filename << " successfully!" << endl;
}

void SimpleUI::readFromFile() {
    string filename;
    cout << "\n=== Read Database from File ===" << endl;
    cout << "Enter filename: ";
    cin >> filename;

    ifstream inFile(filename);
    if (!inFile) {
        cout << "Error: Could not open file for reading!" << endl;
        return;
    }

    db.read(inFile);
    inFile.close();

    cout << "Database loaded from " << filename << " successfully!" << endl;
}

SimpleUI::SimpleUI(StudentDb &db) :
		db(db) {
}

void SimpleUI::generateStudentsFromServer() {
    int numStudents;
    cout << "\n=== Generate Students from Server ===" << endl;
    cout << "How many students to generate? ";
    cin >> numStudents;

    // Connect to server
    boost::asio::ip::tcp::iostream stream("www.hhs.users.h-da.cloud", "4242");

    if (!stream) {
        cout << "Error: Could not connect to server!" << endl;
        return;
    }

    cout << "Connected to server!" << endl;

    // Generate students
    for (int i = 0; i < numStudents; i++) {
        // Send generate command
        stream << "generate" << endl;
        stream.flush();  // CRITICAL: Force send!

        // Read status line: "100 Generating"
        string statusLine;
        getline(stream, statusLine);

        // Read JSON data
        string jsonData;
        getline(stream, jsonData);

        // Read final status: "200 Data generated."
        getline(stream, statusLine);

        // Parse JSON and create student
        try {
            boost::json::value jv = boost::json::parse(jsonData);

            // Extract name
            string firstName = jv.at("name").at("firstName").as_string().c_str();
            string lastName = jv.at("name").at("lastName").as_string().c_str();

            // Extract date of birth
            boost::json::object dobObj = jv.at("dateOfBirth").as_object();
            int day = dobObj.at("date").as_int64();
            int month = dobObj.at("month").as_int64() + 1;  // Month is 0-indexed!
            int year = dobObj.at("year").as_int64() + 1900; // Year since 1900!
            boost::gregorian::date dateOfBirth(year, month, day);

            // Extract location
            boost::json::object locObj = jv.at("location").as_object();
            string street = locObj.at("street").as_string().c_str();
            string postCodeStr = locObj.at("postCode").as_string().c_str();
            unsigned short postCode = stoi(postCodeStr);
            string city = locObj.at("city").as_string().c_str();

            // Create Address and Student
            Address address(street, postCode, city, "");
            Student student(firstName, lastName, dateOfBirth, address);

            db.addStudent(student);

            cout << "Generated student " << (i + 1) << ": "
                 << firstName << " " << lastName << endl;

        } catch (exception& e) {
            cout << "Error parsing JSON: " << e.what() << endl;
        }
    }

    // Send quit command
    stream << "quit" << endl;
    stream.flush();

    // Read final message
    string quitMsg;
    getline(stream, quitMsg);

    cout << "\nGenerated " << numStudents << " students successfully!" << endl;
}

void SimpleUI::run() {
	int choice;
	do {
		cout << "\n=== Student Database Menu ===" << endl;
		cout << "1. Add new Course" << endl;
		cout << "2. List courses" << endl;
		cout << "3. Add new student" << endl;
		cout << "4. Add enrollment" << endl;
		cout << "5. Print student" << endl;
		cout << "6. Search student" << endl;
		cout << "7. Update student" << endl;
		cout << "8. Write database to file" << endl;
		cout << "9. Read database from file" << endl;
		cout << "10. Generate students from server" << endl;
		cout << "0. Exit" << endl;
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			addNewCourse();
			break;
		case 2:
			listCourses();
			break;
		case 3:
			addNewStudent();
			break;
		case 4:
			addEnrollment();
			break;
		case 5:
			printStudent();
			break;
		case 6:
			searchStudent();
			break;
		case 7:
			updateStudent();
			break;
		case 8:
		    writeToFile();
		    break;
		case 9:
		    readFromFile();
		    break;
		case 10:
		    generateStudentsFromServer();
		    break;
		case 0:
			cout << "Exiting..." << endl;
			break;
		default:
			cout << "Invalid choice!" << endl;
		}
	} while (choice != 0);
}
