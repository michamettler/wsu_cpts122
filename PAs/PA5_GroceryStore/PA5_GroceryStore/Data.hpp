#pragma once

#include <iostream>
#include <string>

using std::string;

using std::cin;
using std::cout;
using std::endl;

class Data
{
public: // Member functions
	Data(); // new (empty)
	Data(int customerNumber, int serviceTime, int totalTime); // deep copy constructor
	~Data(); // deconstructor

	const int getCustomerNumber() const;
	void setCustomerNumber(const int newCustomerNumber);

	const int getServiceTime() const;
	void setServiceTime(const int newServiceTime);

	const int getTotalTime() const;
	void setTotalTime(const int newTotalTime);

private:
	int customerNumber;		// Unique identifier; starts at 1; after 24 hours should be reset to 1
	int serviceTime;		// Random time; varies between express and normal lanes; units in
							// minutes
	int totalTime;			// totalTime = serviceTime + sum of serviceTimes of customers in line
							// before this customer; units in minutes

}; // This memory needs to be allocated on the heap!
