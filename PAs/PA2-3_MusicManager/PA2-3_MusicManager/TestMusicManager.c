/*
 * Author: Micha Mettler
 * Date: 09/22/2025
 * Description: Digital Music Manager - test implementation.
 */

#include "TestMusicManager.h"
#include "MusicManager.h"

 // DISCLAIMER FOR SUBMISSION:
 // I couldn't directly test my insert()-Function as it contains user inputs.
 // I could have moved the actual insertion & validation into a different method,
 // but then the input validation would have happened in the end and not after each
 // field, which I thought was inconvenient.
void testInsert()
{
	Node* pSongList = NULL;

	Duration duration = {
		.minutes = 4,
		.seconds = 36
	};

	Record record = {
		 .artist = "Perry, Katy",
		 .album = "Witness",
		 .songTitle = "Chained to the Rhythm",
		 .genre = "pop",
		 .songLength = duration,
		 .timesPlayed = -1,
		 .rating = 6
	};

	int timesPlayedValid = isTimesPlayedValid(record.timesPlayed);
	if (timesPlayedValid == 0) {
		printf("\nValidation for Times Played successfully!\n");
	}
	else {
		printf("\nValidation for Times Played failed!\n");
	}

	int ratingValid = isRatingValid(record.rating);
	if (ratingValid == 0) {
		printf("\nValidation for Rating successfully!\n");
	}
	else {
		printf("\nValidation for Rating failed!\n");
	}

	record.timesPlayed = 1;
	record.rating = 3;

	int success = insertRecordAtFront(&pSongList, record);
	if (success == 1) {
		printf("\nInsert successfully!\n");
	}
	else {
		printf("\nInsert failed!\n");
	}

	if (strcmp(pSongList->data.artist, record.artist) == 0) {
		printf("\nInsert: Update of head pointer successfully!\n");
	}
	else {
		printf("\nInsert: Update of head pointer failed!\n");
	}
}

void testDelete()
{
	Node* pSongList = NULL;

	Duration duration = {
		.minutes = 4,
		.seconds = 36
	};

	Record record = {
		 .artist = "Perry, Katy",
		 .album = "Witness",
		 .songTitle = "Chained to the Rhythm",
		 .genre = "pop",
		 .songLength = duration,
		 .timesPlayed = 3,
		 .rating = 5
	};

	insertRecordAtFront(&pSongList, record);

	int success = deleteNodeByIndex(&pSongList, 0);
	if (success == 1) {
		printf("\Delete successfully!\n");
	}
	else {
		printf("\Delete failed!\n");
	}

	if (pSongList == NULL) {
		printf("\nDelete: Update of head pointer successfully!\n");
	}
	else {
		printf("\nDelete: Update of head pointer failed!\n");
	}

}


