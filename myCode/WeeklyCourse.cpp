/**
 * @file WeeklyCourse.cpp
 * @brief Implementation of WeeklyCourse class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "WeeklyCourse.h"

using namespace std;

WeeklyCourse::WeeklyCourse(unsigned int courseKey, std::string title,
		unsigned char major, float creditPoints,
		boost::date_time::weekdays dayOfWeek,
		boost::posix_time::time_duration startTime,
		boost::posix_time::time_duration endTime) :
		Course(courseKey, title, major, creditPoints), startTime(startTime), endTime(
				endTime), dayOfWeek(dayOfWeek) {
}

boost::posix_time::time_duration WeeklyCourse::getStartTime() const {
	return startTime;
}

boost::posix_time::time_duration WeeklyCourse::getEndTime() const {
	return endTime;
}

boost::date_time::weekdays WeeklyCourse::getDayOfWeek() const {
	return dayOfWeek;
}

void WeeklyCourse::write(std::ostream &out) {
	out << "W;";
	Course::write(out);
	out << ";" << static_cast<int>(dayOfWeek)
		<< ";" << startTime.hours() << ":" << startTime.minutes()
		<< ";" << endTime.hours() << ":" << endTime.minutes() << endl;
}
