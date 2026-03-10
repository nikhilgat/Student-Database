/**
 * @file BlockCourse.cpp
 * @brief Implementation of BlockCourse class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "BlockCourse.h"

using namespace std;

BlockCourse::BlockCourse(unsigned int courseKey, std::string title,
		unsigned char major, float creditPoints,
		boost::gregorian::date startDate, boost::gregorian::date endDate,
		boost::posix_time::time_duration startTime,
		boost::posix_time::time_duration endTime) :
		Course(courseKey, title, major, creditPoints), startDate(startDate), endDate(
				endDate), startTime(startTime), endTime(endTime) {
}

boost::posix_time::time_duration BlockCourse::getStartTime() const {
	return startTime;
}

boost::posix_time::time_duration BlockCourse::getEndTime() const {
	return endTime;
}

boost::gregorian::date BlockCourse::getStartDate() const {
	return startDate;
}

boost::gregorian::date BlockCourse::getEndDate() const {
	return endDate;
}

void BlockCourse::write(std::ostream &out) {
	out << "B;";
	Course::write(out);
	out << ";" << startDate.day() << "." << static_cast<int>(startDate.month()) << "."
			<< startDate.year() << ";" << endDate.day() << "."
			<< static_cast<int>(endDate.month()) << "." << endDate.year() << ";"
			<< startTime.hours() << ":" << startTime.minutes() << ";"
			<< endTime.hours() << ":" << endTime.minutes() << endl;
}
