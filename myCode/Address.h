/**
 * @file Address.h
 * @brief Immutable address data class
 * @author nikhi
 * @date 8 Jan 2026
 */

#ifndef ADDRESS_H_
#define ADDRESS_H_
#include <string>

/**
 * @class Address
 * @brief Represents an immutable postal address
 * 
 * Address is an immutable value class. Once created, its data cannot be changed.
 * To "update" an address, a new Address object must be created.
 */
class Address {
private:
	/** @brief Street name and number */
	std::string street;
	
	/** @brief Postal/ZIP code */
	unsigned short postalCode;
	
	/** @brief City name */
	std::string cityName;
	
	/** @brief Optional additional information (apartment number, etc.) */
	std::string additionalInfo;
	
public:
	/**
	 * @brief Constructor for Address
	 * @param street Street name and number
	 * @param postalCode Postal/ZIP code
	 * @param cityName City name
	 * @param additionalInfo Optional additional information
	 */
	Address(std::string street, unsigned short postalCode, std::string cityName,
			std::string additionalInfo);

	/**
	 * @brief Get the street
	 * @return Street name and number
	 */
	std::string getStreet() const;

	/**
	 * @brief Get the postal code
	 * @return Postal/ZIP code
	 */
	unsigned short getPostalCode() const;

	/**
	 * @brief Get the city name
	 * @return City name
	 */
	std::string getCityName() const;

	/**
	 * @brief Get additional information
	 * @return Additional address information (may be empty)
	 */
	std::string getAdditionalInfo() const;
};

#endif /* ADDRESS_H_ */
