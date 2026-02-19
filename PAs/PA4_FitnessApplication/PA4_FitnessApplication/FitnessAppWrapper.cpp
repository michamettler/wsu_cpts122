//Author: Micha Mettler
//Date: 10/10/2025
//Description: Fitness App Wrapper - Implementation File

#include "FitnessAppWrapper.hpp"

FitnessAppWrapper::FitnessAppWrapper()
{
	// nothing
}

FitnessAppWrapper::~FitnessAppWrapper()
{
	// nothing
}

void FitnessAppWrapper::loadDailyPlan(std::ifstream& fileStream, DietPlan& plan)
{
	fileStream >> plan;
}

void FitnessAppWrapper::loadDailyPlan(std::ifstream& fileStream, ExercisePlan& plan)
{
	fileStream >> plan;
}

void FitnessAppWrapper::loadWeeklyPlan(std::ifstream& fileStream, vector<DietPlan>& weeklyPlan)
{
	weeklyPlan.clear();
	DietPlan tempPlan;

	for (int i = 0; i < 7; i++) {
		loadDailyPlan(fileStream, tempPlan);
		weeklyPlan.push_back(tempPlan);
	}
}

void FitnessAppWrapper::loadWeeklyPlan(std::ifstream& fileStream, vector<ExercisePlan>& weeklyPlan)
{
	weeklyPlan.clear();
	ExercisePlan tempPlan;

	for (int i = 0; i < 7; i++) {
		loadDailyPlan(fileStream, tempPlan);
		weeklyPlan.push_back(tempPlan);
	}
}

void FitnessAppWrapper::displayDailyPlan(DietPlan& plan)
{
	cout << plan;
}

void FitnessAppWrapper::displayDailyPlan(ExercisePlan& plan)
{
	cout << plan;
}

void FitnessAppWrapper::displayWeeklyPlan(vector<DietPlan>& weeklyPlan)
{
	for (int i = 0; i < weeklyPlan.size(); i++) {
		cout << "Day " << (i + 1) << ":" << endl;
		displayDailyPlan(weeklyPlan[i]);
		cout << endl;
	}
}

void FitnessAppWrapper::displayWeeklyPlan(vector<ExercisePlan>& weeklyPlan)
{
	for (int i = 0; i < weeklyPlan.size(); i++) {
		cout << "Day " << (i + 1) << ":" << endl;
		displayDailyPlan(weeklyPlan[i]);
		cout << endl;
	}
}

void FitnessAppWrapper::storeDailyPlan(std::ofstream& fileStream, DietPlan& plan)
{
	fileStream << plan;
}

void FitnessAppWrapper::storeDailyPlan(std::ofstream& fileStream, ExercisePlan& plan)
{
	fileStream << plan;
}

void FitnessAppWrapper::storeWeeklyPlan(std::ofstream& fileStream, vector<DietPlan>& weeklyPlan)
{
	for (int i = 0; i < weeklyPlan.size(); i++) {
		storeDailyPlan(fileStream, weeklyPlan[i]);
	}
}

void FitnessAppWrapper::storeWeeklyPlan(std::ofstream& fileStream, vector<ExercisePlan>& weeklyPlan)
{
	for (int i = 0; i < weeklyPlan.size(); i++) {
		storeDailyPlan(fileStream, weeklyPlan[i]);
	}
}

void FitnessAppWrapper::displayMenu()
{
	cout << "\n--Fitness App --" << endl;
	cout << "1. Load weekly diet plan from file" << endl;
	cout << "2. Load weekly exercise plan from file" << endl;
	cout << "3. Store weekly diet plan to file" << endl;
	cout << "4. Store weekly exercise plan to file" << endl;
	cout << "5. Display weekly diet plan to screen" << endl;
	cout << "6. Display weekly exercise plan to screen" << endl;
	cout << "7. Edit daily diet plan" << endl;
	cout << "8. Edit daily exercise plan" << endl;
	cout << "9. Exit" << endl;
	cout << endl;
	cout << "Enter your choice: ";
}

void FitnessAppWrapper::editPlanMenu(bool isDiet, int day)
{
	int editChoice;

	cout << "\n- Edit Menu -" << endl;
	cout << "1. Edit Goal" << endl;
	cout << "2. Edit Plan Name" << endl;
	cout << "3. Edit Date" << endl;
	cout << "4. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
	cin >> editChoice;

	switch (editChoice)
	{
	case 1:
		if (isDiet) {
			mWeeklyDietPlan[day - 1].editGoal();
		}
		else {
			mWeeklyExercisePlan[day - 1].editGoal();
		}
		break;
	case 2:
		if (isDiet) {
			mWeeklyDietPlan[day - 1].editName();
		}
		else {
			mWeeklyExercisePlan[day - 1].editName();
		}
		break;
	case 3:
		if (isDiet) {
			mWeeklyDietPlan[day - 1].editDate();
		}
		else {
			mWeeklyExercisePlan[day - 1].editDate();
		}
		break;
	case 4:
		cout << "Returning to main menu..." << endl;
		break;
	default:
		cout << "Invalid choice!" << endl;
		break;
	}
}

void FitnessAppWrapper::runApp(void)
{
	int choice = 0;
	int daySelection = 0;

	do {
		displayMenu();
		cin >> choice;

		switch (choice) {
		case 1: { // Load weekly diet plan
			std::ifstream inFile("dietPlans.txt");

			if (inFile.is_open()) {
				loadWeeklyPlan(inFile, mWeeklyDietPlan);
				inFile.close();
				cout << "Weekly diet plan loaded successfully!" << endl;
			}
			else {
				cout << "Error opening dietPlans.txt!" << endl;
			}

			break;
		}

		case 2: { // Load weekly exercise plan
			std::ifstream inFile("exercisePlans.txt");

			if (inFile.is_open()) {
				loadWeeklyPlan(inFile, mWeeklyExercisePlan);

				inFile.close();
				cout << "Weekly exercise plan loaded successfully!" << endl;
			}
			else {
				cout << "Error opening exercisePlans.txt!" << endl;
			}

			break;
		}

		case 3: { // Store weekly diet plan
			std::ofstream outFile("dietPlans.txt");

			if (outFile.is_open()) {
				storeWeeklyPlan(outFile, mWeeklyDietPlan);

				outFile.close();
				cout << "Weekly diet plan saved successfully!" << endl;
			}
			else {
				cout << "Error opening dietPlans.txt!" << endl;
			}

			break;
		}

		case 4: { // Store weekly exercise plan
			std::ofstream outFile("exercisePlans.txt");

			if (outFile.is_open()) {
				storeWeeklyPlan(outFile, mWeeklyExercisePlan);
				outFile.close();
				cout << "Weekly exercise plan saved successfully!" << endl;
			}
			else {
				cout << "Error opening exercisePlans.txt!" << endl;
			}

			break;
		}

		case 5: { // Display weekly diet plan
			if (mWeeklyDietPlan.empty()) {
				cout << "No diet plan loaded!" << endl;
			}
			else {
				cout << "\n- Weekly Diet Plan -" << endl;
				displayWeeklyPlan(mWeeklyDietPlan);
			}

			break;
		}

		case 6: { // Display weekly exercise plan
			if (mWeeklyExercisePlan.empty()) {
				cout << "No exercise plan loaded!" << endl;
			}
			else {
				cout << "\n- Weekly Exercise Plan -" << endl;
				displayWeeklyPlan(mWeeklyExercisePlan);
			}

			break;
		}

		case 7: { // Edit daily diet plan
			if (mWeeklyDietPlan.empty())
			{
				cout << "No diet plan loaded! Please load from file first." << endl;
			}
			else
			{
				cout << "Enter day to edit (1-7): ";
				cin >> daySelection;
				if (daySelection >= 1 && daySelection <= 7)
				{
					editPlanMenu(true, daySelection); // true = diet plan
				}
				else
				{
					cout << "Invalid day!" << endl;
				}
			}
			break;
		}

		case 8: { // Edit daily exercise plan
			if (mWeeklyExercisePlan.empty()) {
				cout << "No exercise plan loaded! Please load from file first." << endl;
			}
			else {
				cout << "Enter day to edit (1-7): ";
				cin >> daySelection;

				if (daySelection >= 1 && daySelection <= 7) {
					editPlanMenu(false, daySelection); // false = exercise plan
				}
				else {
					cout << "Invalid day!" << endl;
				}
			}

			break;
		}

		case 9: { // Exit
			if (!mWeeklyDietPlan.empty()) {
				std::ofstream outFile("dietPlans.txt");

				if (outFile.is_open()) {
					storeWeeklyPlan(outFile, mWeeklyDietPlan);
					outFile.close();
				}
			}
			if (!mWeeklyExercisePlan.empty()) {
				std::ofstream outFile("exercisePlans.txt");

				if (outFile.is_open()) {
					storeWeeklyPlan(outFile, mWeeklyExercisePlan);
					outFile.close();
				}
			}
			cout << "Plans saved. Exiting..." << endl;

			break;
		}

		default: {
			cout << "Invalid choice! Please try again." << endl;

			break;
		}

		}

		cout << endl;

	} while (choice != 9);
}