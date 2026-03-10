/**
 * @file BlockCourse.h
 * @brief Derived class for intensive block courses
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef BLOCKCOURSE_H_
#define BLOCKCOURSE_H_
#include "boost/date_time/gregorian/gregorian.hpp"
#include "boost/date_time/posix_time/posix_time.hpp"
#include "Course.h"

/**
 * @class BlockCourse
 * @brief Represents an intensive block course that runs over consecutive days
 * 
 * BlockCourse extends Course with start/end dates and daily session times
 * for courses that meet intensively over a period of consecutive days.
 */
class BlockCourse : public Course {
private:
	/** @brief First date of the block course */
	boost::gregorian::date startDate;
	
	/** @brief Last date of the block course */
	boost::gregorian::date endDate;
	
	/** @brief Daily start time */
	boost::posix_time::time_duration startTime;
	
	/** @brief Daily end time */
	boost::posix_time::time_duration endTime;
	
public:
	/**
	 * @brief Constructor for BlockCourse
	 * @param courseKey Unique course identifier
	 * @param title Course title
	 * @param major Major code character
	 * @param creditPoints Credit points for the course
	 * @param startDate First date of the block
	 * @param endDate Last date of the block
	 * @param startTime Daily start time
	 * @param endTime Daily end time
	 */
	BlockCourse(unsigned int courseKey,
            std::string title,
            unsigned char major,
            float creditPoints,
			boost::gregorian::date startDate,
			boost::gregorian::date endDate,
			boost::posix_time::time_duration startTime,
			boost::posix_time::time_duration endTime);

	/**
	 * @brief Get the daily start time
	 * @return Start time for each day
	 */
	boost::posix_time::time_duration getStartTime() const;
	
	/**
	 * @brief Get the daily end time
	 * @return End time for each day
	 */
	boost::posix_time::time_duration getEndTime() const;
	
	/**
	 * @brief Get the block start date
	 * @return First date of the block course
	 */
	boost::gregorian::date getStartDate() const;
	
	/**
	 * @brief Get the block end date
	 * @return Last date of the block course
	 */
	boost::gregorian::date getEndDate() const;
	
	/**
	 * @brief Write block course data to output stream
	 * @param out Output stream to write to
	 */
	void write(std::ostream& out) override;
};

#endif /* BLOCKCOURSE_H_ */
