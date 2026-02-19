#include "Data.hpp"

Data::Data()
{
	this->customerNumber = 0;
	this->serviceTime = 0;
	this->totalTime = 0;
}

Data::Data(int customerNumber, int serviceTime, int totalTime)
{
	this->customerNumber = customerNumber;
	this->serviceTime = serviceTime;
	this->totalTime = totalTime;
}

Data::~Data()
{
	// nothing
}

const int Data::getCustomerNumber() const
{
	return this->customerNumber;
}

void Data::setCustomerNumber(const int newCustomerNumber)
{
	if (newCustomerNumber >= 0) {
		this->customerNumber = newCustomerNumber;
	}
	else {
		this->customerNumber = 0;
	}
}

const int Data::getServiceTime() const
{
	return this->serviceTime;
}

void Data::setServiceTime(const int newServiceTime)
{
	if (newServiceTime >= 0) {
		this->serviceTime = newServiceTime;
	}
	else {
		this->serviceTime = 0;
	}
}

const int Data::getTotalTime() const
{
	return this->totalTime;
}

void Data::setTotalTime(const int newTotalTime)
{
	if (newTotalTime >= 0) {
		this->totalTime = newTotalTime;
	}
	else {
		this->totalTime = 0;
	}
}
