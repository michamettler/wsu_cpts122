//Author: Micha Mettler
//Date: 10/10/2025
//Description: Fitness App Wrapper - Header File.

#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "DietPlan.hpp"
#include "ExercisePlan.hpp"

using std::cout;
using std::cin;
using std::endl;
using std::ostream;
using std::vector;

class FitnessAppWrapper
{
private:
	vector<DietPlan> mWeeklyDietPlan;
	vector<ExercisePlan> mWeeklyExercisePlan;

	// load daily & weekly
	void loadDailyPlan(std::ifstream& fileStream, DietPlan& plan);
	void loadDailyPlan(std::ifstream& fileStream, ExercisePlan& plan);
	void loadWeeklyPlan(std::ifstream& fileStream, vector<DietPlan>& weeklyPlan);
	void loadWeeklyPlan(std::ifstream& fileStream, vector<ExercisePlan>& weeklyPlan);

	// display daily & weekly
	void displayDailyPlan(DietPlan& plan);
	void displayDailyPlan(ExercisePlan& plan);
	void displayWeeklyPlan(vector<DietPlan>& weeklyPlan);
	void displayWeeklyPlan(vector<ExercisePlan>& weeklyPlan);

	// store daily & weekly plan
	void storeDailyPlan(std::ofstream& fileStream, DietPlan& plan);
	void storeDailyPlan(std::ofstream& fileStream, ExercisePlan& plan);
	void storeWeeklyPlan(std::ofstream& fileStream, vector<DietPlan>& weeklyPlan);
	void storeWeeklyPlan(std::ofstream& fileStream, vector<ExercisePlan>& weeklyPlan);

	// menu
	void displayMenu();
	void editPlanMenu(bool isDiet, int day); // own

public:
	// constr & deconstr
	FitnessAppWrapper();
	~FitnessAppWrapper();

	// entry point
	void runApp(void);
};

