#pragma once
#include <iostream>
#include <stack>
using std::string;
using std::stack;

class Data
{
private:
	int recordNr;
	int id;
	string name;
	string email;
	int units;
	string program;
	string level;
	int absencesNr;
	stack<string> absencesDates;

public:
	Data(); // empty constructor
	Data(int recordNr, int id, string name, string email, int units,
		string program, string level); // constructor w/ data
	Data(const Data& other); // copy
	~Data(); // destructor

	// getters
	int getRecordNr() const;
	int getId() const;
	string getName() const;
	string getEmail() const;
	int getUnits() const;
	string getProgram() const;
	string getLevel() const;
	int getAbsencesNr() const;
	stack<string> getAbsencesDates() const;

	// setters
	void setRecordNr(int recordNr);
	void setId(int id);
	void setName(string name);
	void setEmail(string email);
	void setUnits(int units);
	void setProgram(string program);
	void setLevel(string level);
	void setAbsencesNr(int absencesNr);
	void setAbsencesDates(stack<string> absencesDates);

	// Helper method for adding absence dates
	void addAbsenceDate(string date);
};