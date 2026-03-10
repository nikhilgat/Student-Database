/**
 * @file WeeklyCourse.h
 * @brief Derived class for courses that meet weekly
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef WEEKLYCOURSE_H_
#define WEEKLYCOURSE_H_
#include "boost/date_time/posix_time/posix_time.hpp"
#include "Course.h"
#include <iostream>

/**
 * @class WeeklyCourse
 * @brief Represents a course that meets on a specific day each week
 * 
 * WeeklyCourse extends Course with scheduling information for courses
 * that meet regularly on the same day and time each week.
 */
class WeeklyCourse: public Course {
private:
	/** @brief Start time of the weekly session */
	boost::posix_time::time_duration startTime;
	
	/** @brief End time of the weekly session */
	boost::posix_time::time_duration endTime;
	
	/** @brief Day of the week the course meets */
	boost::date_time::weekdays dayOfWeek;
	
public:
	/**
	 * @brief Constructor for WeeklyCourse
	 * @param courseKey Unique course identifier
	 * @param title Course title
	 * @param major Major code character
	 * @param creditPoints Credit points for the course
	 * @param dayOfWeek Day of week (0=Sunday, 1=Monday, etc.)
	 * @param startTime Start time of the session
	 * @param endTime End time of the session
	 */
	WeeklyCourse(unsigned int courseKey,
	             std::string title,
	             unsigned char major,
	             float creditPoints,
	             boost::date_time::weekdays dayOfWeek,
	             boost::posix_time::time_duration startTime,
	             boost::posix_time::time_duration endTime);

	/**
	 * @brief Get the start time
	 * @return Start time of the weekly session
	 */
	boost::posix_time::time_duration getStartTime() const;
	
	/**
	 * @brief Get the end time
	 * @return End time of the weekly session
	 */
	boost::posix_time::time_duration getEndTime() const;
	
	/**
	 * @brief Get the day of week
	 * @return Day of week enumeration
	 */
	boost::date_time::weekdays getDayOfWeek() const;
	
	/**
	 * @brief Write weekly course data to output stream
	 * @param out Output stream to write to
	 */
	void write(std::ostream &out) override;
};

#endif /* WEEKLYCOURSE_H_ */
