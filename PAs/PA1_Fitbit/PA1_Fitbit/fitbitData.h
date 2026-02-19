/*
 * Author: Micha Mettler
 * Date: 09/03/25
 * Description: Header file for Fitbit data.
 * Includes definition of sleep enum, FitbitData struct and function prototypes to compute figures like totals, averages, max steps & range of poorest sleep.
 * Also defines length of the FitbitData struct array containing records per minute and the length of the target ID.
 */

#ifndef FITBIT_DATA_H // guard code
#define FITBIT_DATA_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

 // constants
#define SIZE_ARR_ENTRY_PER_MIN 1440
#define LENGTH_TARGET_ID 6

// enumerated types

typedef enum sleep
{
	NONE = 0, ASLEEP = 1, AWAKE = 2, REALLYAWAKE = 3
} Sleep;

// structs

typedef struct fitbit
{
	char patient[10];
	char minute[9];
	double calories;
	double distance;
	unsigned int floors;
	unsigned int heartRate;
	unsigned int steps;
	Sleep sleepLevel;
} FitbitData;

// function declarations - function prototypes

void fileLineParser(FILE* inputFileStream, FitbitData fitbitDataList[]);

double getTotalCalories(FitbitData fitbitDataList[]);

double getTotalDistance(FitbitData fitbitDataList[]);

int getTotalFloors(FitbitData fitbitDataList[]);

int getTotalSteps(FitbitData fitbitDataList[]);

double getAverageHeartrate(FitbitData fitbitDataList[]);

int getMaxStepsPerMinute(FitbitData fitbitDataList[]);

void getPoorestSleepRange(const FitbitData fitbitDataList[], char startMinute[], char endMinute[]);

#endif