/*
* Author: Micha Mettler
* Date: 09/03/2025
* Description: Implementation of Fitbit data.
* Main method to execute the fitbitData code
*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "fitbitData.h"

int main(int argc, char* argv[])
{
	// initialize data structure for records
	FitbitData fitbitDataList[SIZE_ARR_ENTRY_PER_MIN] = {
		{
			.patient = "", .minute = "", .calories = -1, .distance = -1, .floors = -1, .heartRate = -1,
			.sleepLevel = -1, .steps = -1
		}
	};

	// read file
	FILE* inputFileStream = fopen("FitbitData.csv" /*relative file path*/, "r");
	fileLineParser(inputFileStream, fitbitDataList);

	// get figures
	double totalCalories = getTotalCalories(fitbitDataList);
	double totalDistance = getTotalDistance(fitbitDataList);
	int totalFloors = getTotalFloors(fitbitDataList);
	int totalSteps = getTotalSteps(fitbitDataList);
	double avgHeartrate = getAverageHeartrate(fitbitDataList);
	int maxStepsPerMinute = getMaxStepsPerMinute(fitbitDataList);

	char startMinutePoorestSleep[9] = "";
	char endMinutePoorestSleep[9] = "";
	// function call by reference - sleep string values will be updated inside function
	getPoorestSleepRange(fitbitDataList, startMinutePoorestSleep, endMinutePoorestSleep);

	// print figures to console
	printf("Total Calories,Total Distance,Total Floors,Total Steps,Avg Heartrate,Max Steps,Sleep\n");
	printf("%f,%f,%d,%d,%f,%d,%s - %s\n",
		totalCalories,
		totalDistance,
		totalFloors,
		totalSteps,
		avgHeartrate,
		maxStepsPerMinute,
		startMinutePoorestSleep,
		endMinutePoorestSleep);

	// print clean data to console
	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		printf("%s,%s,%f,%f,%d,%d,%d,%d\n",
			fitbitDataList[i].patient,
			fitbitDataList[i].minute,
			fitbitDataList[i].calories,
			fitbitDataList[i].distance,
			fitbitDataList[i].floors,
			fitbitDataList[i].heartRate,
			fitbitDataList[i].steps,
			fitbitDataList[i].sleepLevel
		);
	}

	// create csv file
	FILE* outputFileStream = fopen("Results.csv", "w+");

	// print figures to csv
	fprintf(outputFileStream, "Total Calories,Total Distance,Total Floors,Total Steps,Avg Heartrate,Max Steps,Sleep\n");
	fprintf(outputFileStream, "%f,%f,%d,%d,%f,%d,%s - %s\n",
		totalCalories,
		totalDistance,
		totalFloors,
		totalSteps,
		avgHeartrate,
		maxStepsPerMinute,
		startMinutePoorestSleep,
		endMinutePoorestSleep);

	// print clean data to console
	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		fprintf(outputFileStream, "%s,%s,%f,%f,%d,%d,%d,%d\n",
			fitbitDataList[i].patient,
			fitbitDataList[i].minute,
			fitbitDataList[i].calories,
			fitbitDataList[i].distance,
			fitbitDataList[i].floors,
			fitbitDataList[i].heartRate,
			fitbitDataList[i].steps,
			fitbitDataList[i].sleepLevel
		);
	}

	// close files
	fclose(inputFileStream);
	fclose(outputFileStream);

	return 0;
}
