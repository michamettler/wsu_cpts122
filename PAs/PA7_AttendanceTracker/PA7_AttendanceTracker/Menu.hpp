#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include "List.hpp"
#include "Data.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using std::cout;
using std::cin;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::string;
using std::stringstream;

class Menu
{
public:
	Menu(); // constructor
	~Menu(); // destructor

	void displayMenu();

private:
	List<Data> masterList;

	// menu options
	void importCourseList();
	void loadMasterList();
	void storeMasterList();
	void markAbsences();
	void generateReportMenu();
	void exitProgram();

	// helper functions
	void loadRecords(const string& filename, bool includeAbsences);
	void saveRecords(const string& filename);

	string getCurrentDate();
	string parseCSVField(stringstream& ss);
};