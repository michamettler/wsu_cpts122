/*
* Author: Micha Mettler
* Date: 09/03/2025
* Description: Implementation of Fitbit data.
* Reads Fitbit data (including data cleansing) and puts it into a proper data structure (array with one record per minute).
* Furthermore, this implemenation computes figures like totals, averages, max steps & range of poorest sleep.
* Also contains private helper methods to cleanse the data, do the minute -> array index transation and determine valid sleep entries for better readability.
*/

#define _CRT_SECURE_NO_WARNINGS

#include "fitbitData.h"

// private function definitions

static void cleanseRecord(char record[]);
static void shiftRight(char arr[], const int n, const int i);
static int parseMinutesToIndex(char minutes[]);
static int isValidSleepScore(FitbitData fitbitDataList[], int i);

// public functions

void fileLineParser(FILE* inputFileStream, FitbitData fitbitDataList[]) {
	char record[256] = ""; // empty string record[0] = '\0'

	if (inputFileStream != NULL) { // check for success

		int lineCount = 0;
		char targetId[LENGTH_TARGET_ID] = "";

		while (fgets(record, 256, inputFileStream) != NULL) { // read each record in the file as a string
			if (lineCount == 0) {
				// target line - extract target id
				strtok(record, ",");
				strcpy(targetId, strtok(NULL, ","));
			}
			else if (lineCount == 1) {
				// headers - do nothing
			}
			else {
				// data cleansing - replace missing values with invalid ones (-1)
				cleanseRecord(record);

				// build FitbitData struct
				FitbitData fitbitData;
				strcpy(fitbitData.patient, strtok(record, ","));
				strcpy(fitbitData.minute, strtok(NULL, ","));
				fitbitData.calories = atof(strtok(NULL, ","));
				fitbitData.distance = atof(strtok(NULL, ","));
				fitbitData.floors = atoi(strtok(NULL, ","));
				fitbitData.heartRate = atoi(strtok(NULL, ","));
				fitbitData.steps = atoi(strtok(NULL, ","));
				fitbitData.sleepLevel = atoi(strtok(NULL, "\n"));

				// add struct to array if target ID matches
				if (strcmp(fitbitData.patient, targetId) == 0) {
					char minutesCopy[9];
					strcpy(minutesCopy, fitbitData.minute);
					int index = parseMinutesToIndex(minutesCopy);

					fitbitDataList[index] = fitbitData; // index represents minute -> only one record per minute (no duplicates - dedupe)
				}
			}
			lineCount++;
		}

		fclose(inputFileStream); // close the screen/file
	}
}

double getTotalCalories(FitbitData fitbitDataList[]) {
	double total = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].calories != -1) { // filter invalid values (-1)
			total += fitbitDataList[i].calories;
		}
	}

	return total;
}

double getTotalDistance(FitbitData fitbitDataList[]) {
	double total = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].distance != -1) { // filter invalid values (-1)
			total += fitbitDataList[i].distance;
		}
	}

	return total;
}

int getTotalFloors(FitbitData fitbitDataList[]) {
	int total = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].floors != -1) { // filter invalid values (-1)
			total += fitbitDataList[i].floors;
		}
	}

	return total;
}

int getTotalSteps(FitbitData fitbitDataList[]) {
	int total = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].steps != -1) { // filter invalid values (-1)
			total += fitbitDataList[i].steps;
		}
	}

	return total;
}

double getAverageHeartrate(FitbitData fitbitDataList[])
{
	double total = 0;
	int validLength = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].heartRate != -1) { // filter invalid values (-1)
			total += fitbitDataList[i].heartRate;
			validLength++;
		}
	}

	return total / validLength;
}

int getMaxStepsPerMinute(FitbitData fitbitDataList[])
{
	int max = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {
		if (fitbitDataList[i].steps != -1 // filter invalid values (-1)
			&& fitbitDataList[i].steps >= max) {
			max = fitbitDataList[i].steps;
		}
	}

	return max;

}

void getPoorestSleepRange(const FitbitData fitbitDataList[], char startMinute[], char endMinute[]) {
	int sum = 0;
	int max = 0;

	int currStartIndex = -1;
	int startIndex = -1;
	int endIndex = -1;

	int ongoingRange = 0;

	for (int i = 0; i < SIZE_ARR_ENTRY_PER_MIN; i++) {

		if (isValidSleepScore(fitbitDataList, i)) {
			if (!ongoingRange) {
				// set new range
				ongoingRange = 1;
				currStartIndex = i;
				sum = fitbitDataList[i].sleepLevel;
			}
			else {
				// go on
				sum += fitbitDataList[i].sleepLevel;
			}

			// check if new max
			if (sum >= max) {
				startIndex = currStartIndex;
				endIndex = i;
				max = sum;
			}
		}
		else {
			// reset range
			sum = 0;
			ongoingRange = 0;
			currStartIndex = -1;
		}

	}

	if (startIndex != -1 && endIndex != -1) {
		strcpy(startMinute, fitbitDataList[startIndex].minute);
		strcpy(endMinute, fitbitDataList[endIndex].minute);
	}
	else { // no poor sleep scores found
		strcpy(startMinute, "-1");
		strcpy(endMinute, "-1");
	}
}

// private helper functions

static void cleanseRecord(char record[]) {
	int inWordCount = 0; // keep track of how many chars occured between two delim's
	int len = strlen(record);

	for (int i = 0; record[i] != '\0'; i++) {
		if (record[i] == ',' || record[i] == '\n') { // check if delim occurs or if it's the end of line (-> delimiter of last field)
			if (inWordCount == 0) {					 // no chars between two delim's -> adjacent delim's
				shiftRight(record, len, i);			 // shift rest of string two chars to the right to make space for invalid value (-1)

				// insert -1 to signal invalid value
				record[i] = '-';
				record[i + 1] = '1';
				len += 2;
				i += 2;
			}
			inWordCount = 0;
		}
		else {
			inWordCount++;
		}
	}
}

static void shiftRight(char arr[], const int n, const int i) {
	// iterate backwards from end of string to pos of delim & shift two chars to the right in every iteration
	for (int k = n; k >= i; k--) {
		arr[k + 2] = arr[k];
	}
}

static int parseMinutesToIndex(char minutes[]) {
	// calc index based on amount of total minutes passed since midnight
	char h[3];
	strcpy(h, strtok(minutes, ":"));
	char m[3];
	strcpy(m, strtok(NULL, ":"));

	return atoi(h) * 60 + atoi(m);
}

static int isValidSleepScore(const FitbitData fitbitDataList[], int i) {
	return fitbitDataList[i].sleepLevel != -1	// is a valid value (not -1)
		&& fitbitDataList[i].sleepLevel > 1		// does sleep score meet threshold
		&& (i <= 480 || i >= 1260);				// are sleep minutes in range (08:00 * 60 = 480, 21:00 * 60 = 1260)
}
