//Author: Micha Mettler
//Date: 10/10/2025
//Description: Exercise Plan - Implementation.

#include "ExercisePlan.hpp"

// rule of three

ExercisePlan::ExercisePlan(int newStepGoal, std::string newPlanName, std::string newDate)
{
	this->mStepGoal = newStepGoal;
	this->mPlanName = newPlanName;
	this->mDate = newDate;
}

ExercisePlan::ExercisePlan(const ExercisePlan& copy)
{
	*this = copy;
}

ExercisePlan::~ExercisePlan()
{
	// nothing
}

// getter

int ExercisePlan::getStepGoal() const
{
	return mStepGoal;
}

std::string ExercisePlan::getPlanName() const
{
	return mPlanName;
}

std::string ExercisePlan::getDate() const
{
	return mDate;
}

// setter

void ExercisePlan::setStepGoal(const int newStepGoal)
{
	if (this->mStepGoal >= 0) // this is validating the parameter
	{
		this->mStepGoal = newStepGoal;
	}
	else
	{
		cout << "Could not update step goal, has to be greater than zero." << endl;
		this->mStepGoal = 0;
	}
}

void ExercisePlan::setPlanName(const std::string newPlanName)
{
	this->mPlanName = newPlanName;
}

void ExercisePlan::setDate(const std::string newDate)
{
	this->mDate = newDate;
}

void ExercisePlan::editGoal()
{
	cout << "Edit your new Step Goal: " << endl;
	int newGoal;
	cin >> newGoal;

	this->setStepGoal(newGoal);

	cout << "New Exercise Plan: " << *this << endl;
}

void ExercisePlan::editName()
{
	cout << "Edit your new Plan Name: " << endl;
	cin.ignore(1000, '\n'); // Clear buffer
	std::string newName;
	std::getline(cin, newName);
	this->setPlanName(newName);
	cout << "New Exercise Plan: " << *this << endl;
}

void ExercisePlan::editDate()
{
	cout << "Edit your new Date (mm/dd/yyyy): " << endl;
	cin.ignore(1000, '\n'); // Clear buffer
	std::string newDate;
	std::getline(cin, newDate);
	this->setDate(newDate);
	cout << "New Exercise Plan: " << *this << endl;
}

// non member functions

std::ostream& operator<<(std::ostream& lhs, ExercisePlan& rhs)
{
	lhs << "Step Goal: " << rhs.getStepGoal() << " Plan Name: " << rhs.getPlanName()
		<< " Date: " << rhs.getDate();

	return lhs;
}

std::ofstream& operator<<(std::ofstream& lhs, ExercisePlan& rhs)
{
	lhs << rhs.getPlanName() << endl;
	lhs << rhs.getStepGoal() << endl;
	lhs << rhs.getDate() << endl;
	lhs << endl;
	return lhs;
}

std::ifstream& operator>>(std::ifstream& lhs, ExercisePlan& rhs)
{
	std::string planName;
	int stepGoal;
	std::string date;

	std::getline(lhs, planName);
	lhs >> stepGoal;
	lhs.ignore(1024, '\n');
	std::getline(lhs, date);
	lhs.ignore(1024, '\n');

	rhs.setPlanName(planName);
	rhs.setStepGoal(stepGoal);
	rhs.setDate(date);

	return lhs;
}
