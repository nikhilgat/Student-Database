/**
 * @file Address.cpp
 * @brief Implementation of Address class methods
 * @author nikhi
 * @date 8 Jan 2026
 */

#include "Address.h"

using namespace std;

Address::Address(string street, unsigned short postalCode, string cityName,
		string additionalInfo) :
		street(street), postalCode(postalCode), cityName(cityName), additionalInfo(
				additionalInfo) {
}

std::string Address::getStreet() const {
	return street;
}

unsigned short Address::getPostalCode() const {
	return postalCode;
}

std::string Address::getCityName() const {
	return cityName;
}

std::string Address::getAdditionalInfo() const {
	return additionalInfo;
}
