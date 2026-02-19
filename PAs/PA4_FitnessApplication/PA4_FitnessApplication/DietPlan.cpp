//Author: Micha Mettler
//Date: 10/10/2025
//Description: Diet Plan - Header File.

#include "DietPlan.hpp"

// rule of three

DietPlan::DietPlan(int newCaloriesGoal, std::string newPlanName, std::string newDate)
{
	this->mCaloriesGoal = newCaloriesGoal;
	this->mPlanName = newPlanName;
	this->mDate = newDate;
}

DietPlan::DietPlan(const DietPlan& copy)
{
	*this = copy;
}

DietPlan::~DietPlan()
{
	// nothing
}

// getter

int DietPlan::getCaloriesGoal() const
{
	return mCaloriesGoal;
}

std::string DietPlan::getPlanName() const
{
	return mPlanName;
}

std::string DietPlan::getDate() const
{
	return mDate;
}

// setter

void DietPlan::setCaloriesGoal(const int newCaloriesGoal)
{
	if (this->mCaloriesGoal >= 0) // this is validating the parameter
	{
		this->mCaloriesGoal = newCaloriesGoal;
	}
	else
	{
		cout << "Could not update calories goal, has to be greater than zero." << endl;
		this->mCaloriesGoal = 0;
	}
}

void DietPlan::setPlanName(const std::string newPlanName)
{
	this->mPlanName = newPlanName;
}

void DietPlan::setDate(const std::string newDate)
{
	this->mDate = newDate;
}

void DietPlan::editGoal()
{
	cout << "Edit your new Calories Goal: " << endl;
	int newGoal;
	cin >> newGoal;

	this->setCaloriesGoal(newGoal);

	cout << "New Diet Plan: " << *this << endl;
}

void DietPlan::editName()
{
	cout << "Edit your new Plan Name: " << endl;
	cin.ignore(1000, '\n'); // Clear buffer
	std::string newName;
	std::getline(cin, newName);
	this->setPlanName(newName);
	cout << "New Exercise Plan: " << *this << endl;
}

void DietPlan::editDate()
{
	cout << "Edit your new Date (mm/dd/yyyy): " << endl;
	cin.ignore(1000, '\n'); // Clear buffer
	std::string newDate;
	std::getline(cin, newDate);
	this->setDate(newDate);
	cout << "New Exercise Plan: " << *this << endl;
}

// non member functions

std::ostream& operator<<(std::ostream& lhs, DietPlan& rhs)
{
	lhs << "Calories Goal: " << rhs.getCaloriesGoal() << " Plan Name: " << rhs.getPlanName()
		<< " Date: " << rhs.getDate();

	return lhs;
}

std::ofstream& operator<<(std::ofstream& lhs, DietPlan& rhs)
{
	lhs << rhs.getPlanName() << endl;
	lhs << rhs.getCaloriesGoal() << endl;
	lhs << rhs.getDate() << endl;
	lhs << endl;
	return lhs;
}

std::ifstream& operator>>(std::ifstream& lhs, DietPlan& rhs)
{
	std::string planName;
	int caloriesGoal;
	std::string date;

	std::getline(lhs, planName);
	lhs >> caloriesGoal;
	lhs.ignore(1024, '\n');
	std::getline(lhs, date);
	lhs.ignore(1024, '\n');

	rhs.setPlanName(planName);
	rhs.setCaloriesGoal(caloriesGoal);
	rhs.setDate(date);

	return lhs;
}
