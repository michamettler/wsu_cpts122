//Author: Micha Mettler
//Date: 10/10/2025
//Description: Exercise Plan - Header File.

#pragma once

#include <iostream>
#include <fstream>
#include <string>

using std::cout; // allows us to use cout
using std::cin;
using std::endl;
using std::ostream;
using std::ofstream;
using std::ifstream;

class ExercisePlan
{
private:
	int mStepGoal;
	std::string mPlanName;
	std::string mDate;
public:
	ExercisePlan(int newStepGoal = 0, std::string newPlanName = "", std::string newDate = "");
	ExercisePlan(const ExercisePlan& copy);
	~ExercisePlan();

	// member functions
	// gettes - accessors
	int getStepGoal() const;
	std::string getPlanName() const;
	std::string getDate() const;

	// setters - mutators
	void setStepGoal(const int newStepGoal);
	void setPlanName(const std::string newPlanName);
	void setDate(const std::string newDate);

	// other member functions
	void editGoal();
	void editName(); // own
	void editDate(); // own
};

// this is declaring an overloaded operator! it's a nonmember operator.
// we want to use the stream insertion operator (<<) on ExercisePlan objects

std::ostream& operator<< (std::ostream& lhs, ExercisePlan& rhs);   // display to screen
std::ofstream& operator<< (std::ofstream& lhs, ExercisePlan& rhs);   // write to file
std::ifstream& operator>> (std::ifstream& lhs, ExercisePlan& rhs);   // read  from file
