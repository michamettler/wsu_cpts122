#include "Data.hpp"

Data::Data()
	: recordNr(0), id(0), name(""), email(""), units(0),
	program(""), level(""), absencesNr(0), absencesDates()
{
}

Data::Data(int recordNr, int id, string name, string email, int units,
	string program, string level)
	: recordNr(recordNr), id(id), name(name), email(email), units(units),
	program(program), level(level), absencesNr(0), absencesDates()
{
}

Data::Data(const Data& other)
	: recordNr(other.recordNr), id(other.id), name(other.name),
	email(other.email), units(other.units), program(other.program),
	level(other.level), absencesNr(other.absencesNr),
	absencesDates(other.absencesDates)
{
}

Data::~Data()
{
	// nothing
}

// getters
int Data::getRecordNr() const {
	return recordNr;
}

int Data::getId() const {
	return id;
}

string Data::getName() const {
	return name;
}

string Data::getEmail() const {
	return email;
}

int Data::getUnits() const {
	return units;
}

string Data::getProgram() const {
	return program;
}

string Data::getLevel() const {
	return level;
}

int Data::getAbsencesNr() const {
	return absencesNr;
}

stack<string> Data::getAbsencesDates() const {
	return absencesDates;
}

// setters
void Data::setRecordNr(int recordNr) {
	this->recordNr = recordNr;
}

void Data::setId(int id) {
	this->id = id;
}

void Data::setName(string name) {
	this->name = name;
}

void Data::setEmail(string email) {
	this->email = email;
}

void Data::setUnits(int units) {
	this->units = units;
}

void Data::setProgram(string program) {
	this->program = program;
}

void Data::setLevel(string level) {
	this->level = level;
}

void Data::setAbsencesNr(int absencesNr) {
	this->absencesNr = absencesNr;
}

void Data::setAbsencesDates(stack<string> absencesDates) {
	this->absencesDates = absencesDates;
}

void Data::addAbsenceDate(string date) {
	absencesDates.push(date);
	absencesNr++;
}