#include "Data.hpp"

Data::Data()
{
	this->englishText = '\0';
	this->morseCode = "";
}

Data::Data(const char englishText, const string& morseCode)
{
	this->englishText = englishText;
	this->morseCode = morseCode;
}

Data::Data(const Data& other)
{
	this->englishText = other.englishText;
	this->morseCode = other.morseCode;
}

Data::~Data()
{
	// nothing
}

string Data::getMorseCode() const
{
	return this->morseCode;
}

void Data::setMorseCode(const string& newMorseCode)
{
	this->morseCode = newMorseCode;
}

char Data::getEnglishText() const
{
	return this->englishText;
}

void Data::setEnglishText(const char newEnglishText)
{
	this->englishText = newEnglishText;
}

bool Data::operator<(const Data& other) const
{
	return this->englishText < other.englishText;
}

bool Data::operator>(const Data& other) const
{
	return this->englishText > other.englishText;
}

bool Data::operator==(const Data& other) const
{
	return this->englishText == other.englishText;
}

std::ostream& operator<<(std::ostream& os, const Data& data)
{
	os << data.morseCode;
	return os;
}
