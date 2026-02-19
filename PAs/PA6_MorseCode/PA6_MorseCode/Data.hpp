#pragma once

#include <iostream>
#include <string>

using std::string;

using std::cin;
using std::cout;
using std::endl;

class Data
{
public:
	Data(); // empty constructor
	Data(const char englishText, const string& morseCode); // constructor w/ data
	Data(const Data& other); // copy
	~Data(); // destructor

	string getMorseCode() const;
	void setMorseCode(const string& newMorseCode);

	char getEnglishText() const;
	void setEnglishText(const char newEnglishText);

	bool operator<(const Data& other) const;
	bool operator>(const Data& other) const;
	bool operator==(const Data& other) const;
	friend std::ostream& operator<<(std::ostream& os, const Data& data);

private:
	string morseCode;
	char englishText;
};

