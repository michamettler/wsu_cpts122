//Author: Micha Mettler
//Date: 10/10/2025
//Description: Diet Plan - Header File.

#pragma once

#include <iostream>
#include <string>
#include <fstream>

using std::cout; // allows us to use cout
using std::cin;
using std::endl;
using std::ostream;

class DietPlan
{
private:
	int mCaloriesGoal;
	std::string mPlanName;
	std::string mDate;
public:
	DietPlan(int newCaloriesGoal = 0, std::string newPlanName = "", std::string newDate = "");
	DietPlan(const DietPlan& copy);
	~DietPlan();

	// member functions
	// gettes - accessors
	int getCaloriesGoal() const;
	std::string getPlanName() const;
	std::string getDate() const;

	// setters - mutators
	void setCaloriesGoal(const int newCaloriesGoal);
	void setPlanName(const std::string newPlanName);
	void setDate(const std::string newDate);

	// other member functions
	void editGoal();
	void editName(); // own
	void editDate(); // own
};

// this is declaring an overloaded operator! it's a nonmember operator.
// we want to use the stream insertion operator (<<) on DietPlan objects
std::ostream& operator<< (std::ostream& lhs, DietPlan& rhs); // display to screen
std::ofstream& operator<< (std::ofstream& lhs, DietPlan& rhs);   // write to file
std::ifstream& operator>> (std::ifstream& lhs, DietPlan& rhs);   // read  from file

