/*
 * Author: Micha Mettler
 * Date: 09/22/2025
 * Description: Digital Music Manager - Implementation.
 */

#include "MusicManager.h"

 // private helper functions

 // list functions
static Node* makeNode(Record newData);

// display functions
static void printRecord(const Record* pSongList, const int songNr);
static void displayRecords(Node* pSongList);

// Returns Record struct of a node based on index position in linked list.
static Record getRecordByIndex(Node* pSongList, const int searchIndex);

// Prints the records belonging to an artist including the current number in the playlist.
// Returns amount of records belonging to artist.
static int displayRecordByArtist(Node* pSongList, const char* searchArtist);
// Prints the records with the same song title including the current number in the playlist.
// Returns amount of records with this song title.
static int displayRecordByTitle(Node* pSongList, const char* searchTitle);

// Returns the index of a record based on the artist.
// If more than one songs exist per artist, the index of the first one found is returned.
// If no record found by this artist, -1 is returned.
static int getFirstIndexByArtist(Node* pSongList, const char* searchArtist);
// Returns the index of a record based on the title.
// If more than one songs exist with this title, the index of the first one found is returned.
// If no record found by this title, -1 is returned.
static int getFirstIndexByTitle(Node* pSongList, const char* searchTitle);

// Asks the user to enter a song based on the artist.
// If more than one songs exist per artist, the user has to select which one.
// If no record is selected, -1 is returned.
static int askForSongByArtist(Node* pSongList);
// Asks the user to enter a song based on the title.
// If more than one songs with the same title exist, the user has to select which one.
// If no record is selected, -1 is returned.
static int askForSongByTitle(Node* pSongList);

// helper method to read int, returns read value
static int readInt();
// helper method to read int, updates the newValue param by reference and returns int for success
static int readString(char* newValue, size_t len);
// helper function to check if a string contains a special character
static int containsSymbol(const char* str, char symbol);

// compares two records based on the selected sorting more
static int isGreaterBasedOnSelectedMode(Record l, Record r, int sortMode);

// displays a song (2s wait)
static void playSong(Node* pNode, int displayIndex);

// ------------------------------------------------------------------------------

// public functions

// I/O

void clearInputBuffer(void) {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {
	}
}

void stripNewline(char* str) {
	size_t len = strlen(str);
	if (len > 0 && str[len - 1] == '\n') {
		str[len - 1] = '\0';
	}
}

// business logic

void load(Node** pSongList) {
	FILE* inputFileStream = fopen("musicPlayList.csv", "r");
	if (inputFileStream == NULL) {
		perror("Could not open file 'musicPlayList.csv'");
	}
	else {
		char record[FIELD_MAX_LENGTH] = ""; // empty string record[0] = '\0'

		if (inputFileStream != NULL) { // check for success

			while (fgets(record, FIELD_MAX_LENGTH, inputFileStream) != NULL) { // read each record in the file as a string

				Record newRecord;

				char recordCpy[FIELD_MAX_LENGTH];
				strcpy(recordCpy, record); // copy record for quoted titles

				if (record[0] == '\"') {
					// quoted title
					strcpy(newRecord.artist, strtok(recordCpy, "\"")); // get artist based on quote (strtok with copy)
					strtok(record, ","); // ignore first delim for artist (new strtok iteration w/ record)
					strtok(NULL, ","); // ignore second delim for artist

					strcpy(newRecord.album, strtok(NULL, ",")); // get album
				}
				else {
					// unquoted title
					strcpy(newRecord.artist, strtok(record, ",")); // get title (new strtok iteration w/ record)
					strcpy(newRecord.album, strtok(NULL, ",")); // get album
				}

				// store other attributes
				strcpy(newRecord.songTitle, strtok(NULL, ","));
				strcpy(newRecord.genre, strtok(NULL, ","));
				char* durationBefore = strtok(NULL, ",");
				newRecord.timesPlayed = atoi(strtok(NULL, ","));
				newRecord.rating = atoi(strtok(NULL, ","));

				// parse duration
				char* min = strtok(durationBefore, ":");
				char* sec = strtok(NULL, "\n");
				Duration duration = { .minutes = atoi(min), atoi(sec) };
				newRecord.songLength = duration;

				int success = insertRecordAtFront(pSongList, newRecord);
				if (!success) {
					printf("Error.\n");
				}
			}
		}
		fclose(inputFileStream);
		printf("Load complete.\n");
	}
}

void store(Node* pSongList)
{
	// create csv file
	FILE* outputFileStream = fopen("musicPlayList.csv", "w");

	// print current list to console
	Node* pCur = pSongList;
	while (pCur != NULL) {
		// add quotes if artist contains delim (,)
		char artist[FIELD_MAX_LENGTH];
		if (containsSymbol(pCur->data.artist, ',')) {
			sprintf(artist, "\"%s\"", pCur->data.artist);
		}
		else {
			strcpy(artist, pCur->data.artist);
		}

		// write to file
		fprintf(outputFileStream, "%s,%s,%s,%s,%d:%d,%d,%d\n",
			artist,
			pCur->data.album,
			pCur->data.songTitle,
			pCur->data.genre,
			pCur->data.songLength.minutes,
			pCur->data.songLength.seconds,
			pCur->data.timesPlayed,
			pCur->data.rating
		);

		pCur = pCur->pNext;
	}

	fclose(outputFileStream);
	printf("Store complete.\n");
}

void display(Node* pSongList) {
	printf("\nDisplay Menu:\n");
	printf("[1] Print all records\n");
	printf("[2] Print all records that match an artist\n");
	printf("Enter choice: ");

	int mode = readInt();

	if (mode == 1) {
		// display all records
		displayRecords(pSongList);
	}
	else if (mode == 2) {
		// let user choose which artist
		char artist[FIELD_MAX_LENGTH];
		printf("Enter artist name: ");
		if (fgets(artist, sizeof(artist), stdin) != NULL) {
			stripNewline(artist);
			if (artist[0] == '\0') {
				printf("No artist given, back to main menu.\n");
			}
			else {
				displayRecordByArtist(pSongList, artist);
			}
		}
		else {
			printf("Invalid input, back to main menu.\n");
		}
	}
	else {
		printf("Invalid choice, back to main menu.\n");
	}
}

void edit(Node* pSongList) {
	printf("\nEdit Menu:\n");

	int searchIndex = askForSongByArtist(pSongList);

	if (searchIndex != -1) {
		// choose attribute to edit
		printf("\nEnter attribute number for the record you want to edit.\n");
		printf("[%d] Artist\n[%d] Album\n[%d] Title\n[%d] Genre\n[%d] Length (MM:SS)\n",
			FIELD_ARTIST, FIELD_ALBUM, FIELD_SONG_TITLE, FIELD_GENRE, FIELD_SONG_LENGTH);
		printf("\nEnter choice: ");

		int attr = readInt();

		Record updatedRecord = getRecordByIndex(pSongList, searchIndex);

		char newValue[FIELD_MAX_LENGTH];
		printf("Enter new value: ");
		int success = readString(newValue, FIELD_MAX_LENGTH);
		if (success == -1) {
			return;
		}

		// set field according to user selection (based on number)
		switch (attr) {
		case FIELD_ALBUM: {
			strcpy(updatedRecord.album, newValue);
			break;
		}
		case FIELD_ARTIST: {
			strcpy(updatedRecord.artist, newValue);
			break;
		}
		case FIELD_SONG_TITLE: {
			strcpy(updatedRecord.songTitle, newValue);
			break;
		}
		case FIELD_GENRE: {
			strcpy(updatedRecord.genre, newValue);
			break;
		}
		case FIELD_SONG_LENGTH: {
			int mm = 0, ss = 0;
			if (sscanf(newValue, "%d:%d", &mm, &ss) != 2) {
				printf("Invalid duration.\n");
				return;
			}
			char* min = strtok(newValue, ":");
			char* sec = strtok(NULL, "\n");
			Duration duration = { .minutes = atoi(min), atoi(sec) };
			updatedRecord.songLength = duration;
			break;
		}
		default:
			printf("Invalid choice, please try again.\n");
			break;
		}

		// execute update
		int index = 0;

		Node* pCur = pSongList;
		while (pCur != NULL) {
			if (searchIndex == index) {
				pCur->data = updatedRecord; // found; update the record
				return;
			}
			pCur = pCur->pNext;
			index++;
		}
	}

}

void rate(Node* pSongList)
{
	printf("\nRate Menu:\n");
	int searchIndex = askForSongByArtist(pSongList);

	if (searchIndex != -1) {

		printf("Enter rating: ");
		int rating = readInt();

		if (isRatingValid(rating)) {
			int index = 0;

			Node* pCur = pSongList;
			while (pCur != NULL) {
				if (searchIndex == index) {
					pCur->data.rating = rating; // found; update the record
					return;
				}
				pCur = pCur->pNext;
				index++;
			}
		}
	}
}

void play(Node* pSongList)
{
	printf("\nPlay Menu:\n");
	int startIndex = askForSongByTitle(pSongList);

	if (startIndex != -1) {
		int index = 0;
		Node* pCur = pSongList;

		printf("\nStart Jamming\n");
		while (pCur != NULL) {
			if (index >= startIndex) {
				playSong(pCur, index);
			}
			pCur = pCur->pNext;
			index++;
		}
	}
}

void insert(Node** pSongList)
{
	printf("\nRecord Creation:\n");
	Record newRecord;
	int success = 0;
	char newValue[FIELD_MAX_LENGTH];

	// string fields

	printf("\nEnter Artist Name: ");
	success = readString(newValue, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}
	strcpy(newRecord.artist, newValue);

	printf("\nEnter Album Name: ");
	success = readString(newValue, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}
	strcpy(newRecord.album, newValue);

	printf("\nEnter Song Title: ");
	success = readString(newValue, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}
	strcpy(newRecord.songTitle, newValue);

	printf("\nEnter Genre: ");
	success = readString(newValue, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}
	strcpy(newRecord.genre, newValue);

	// duration

	printf("\nEnter Length (MM:SS): ");
	success = readString(newValue, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}
	int mm = 0, ss = 0;
	if (sscanf(newValue, "%d:%d", &mm, &ss) != 2) {
		printf("Invalid duration.\n");
		return;
	}
	char* min = strtok(newValue, ":");
	char* sec = strtok(NULL, "\n");
	Duration duration = { .minutes = atoi(min), atoi(sec) };
	newRecord.songLength = duration;

	// rating

	printf("\nEnter rating: ");
	int rating = readInt();
	if (!isRatingValid(rating)) {
		return;
	}
	newRecord.rating = rating;

	// timesPlayed
	printf("\nEnter Times Played: ");
	int timesPlayed = readInt();
	if (!isTimesPlayedValid(timesPlayed)) {
		return;
	}
	newRecord.timesPlayed = timesPlayed;

	// insert
	success = insertRecordAtFront(pSongList, newRecord);
	if (!success) {
		printf("Error during record creation");
	}
	else {
		printf("Song successfully created!\n");
	}
}

void sort(Node** pSongList)
{
	printf("\nSort Playlist Menu:\n");
	printf("[%d] Sort based on artist(A - Z)\n", SORT_ARTIST);
	printf("[%d] Sort based on album title(A - Z)\n", SORT_ALBUM);
	printf("[%d] Sort based on rating(1 - 5)\n", SORT_RATING);
	printf("[%d] Sort based on times played(largest - smallest)\n", SORT_TIMES);
	printf("Enter choice: ");

	int sortMode = readInt();

	if (!(SORT_ARTIST <= sortMode && sortMode <= SORT_TIMES)) {
		printf("Invalid mode selected, return to main menu!");
	}
	if (sortMode != -1) {
		if (*pSongList == NULL) return;

		int swapped;
		Node* pCur;
		Node* pTail = NULL;

		// disclaier - bubble sort algo found online - https://www.geeksforgeeks.org/dsa/bubble-sort-on-doubly-linked-list/

		// Keep going until no swaps occur in a pass
		do {
			swapped = 0;
			pCur = *pSongList;

			// Traverse through the list and swap adjacent
			// nodes if they are in the wrong order
			while (pCur->pNext != pTail) { // compare pointers
				if (isGreaterBasedOnSelectedMode(pCur->data, pCur->pNext->data, sortMode)) {

					// Swap the data of the current node 
					// and next node
					Record swap_data = pCur->data;
					pCur->data = pCur->pNext->data;
					pCur->pNext->data = swap_data;

					swapped = 1;
				}
				pCur = pCur->pNext;
			}

			// Reduce the effective list size after 
			// each pass
			pTail = pCur;
		} while (swapped);

	}
}

void shuffle(Node* pSongList)
{
	if (!pSongList) { // empty
		puts("Can't shuffle, empty list");
		return;
	}

	int length = 0;
	for (Node* p = pSongList; p; p = p->pNext) {
		length++;
	}

	if (length <= 1) { // only one element, just print
		printRecord(&pSongList->data, 1);
		pSongList->data.timesPlayed = pSongList->data.timesPlayed + 1;
		return;
	}

	int* order = (int*)malloc(length * sizeof * order);
	int* freq = (int*)malloc(length * sizeof * freq);
	if (!order || !freq) {
		// out of memory
		free(order);
		free(freq);
		return;
	}

	// initialize frequency table
	for (int i = 0; i < length; ++i) {
		freq[i] = 0;
	}

	// fill order
	int filled = 0;
	while (filled < length) {
		int randomIndex = rand() % length;     // random number between 0-length => this is our random index
		if (!freq[randomIndex]) {              // check if index has already been used (frequency table)
			freq[randomIndex] = 1;
			order[filled++] = randomIndex;
		}
	}

	// play
	printf("\nStart Jamming\n");

	Node* pCur = pSongList;
	int index = 0;
	for (int i = 0; i < length; i++) {
		int target = order[i];

		while (index != target) {	// moving through list
			if (index < target) {	// read from front until correct node found
				pCur = pCur->pNext;
				index++;
			}
			else {					// read from back until correct node found
				pCur = pCur->pPrev;
				index--;
			}
		}

		playSong(pCur, target);
	}

	free(freq);
	free(order);
}

void delete(Node** pSongList) {
	printf("\nRecord Deletion:\n");

	int searchIndex = askForSongByTitle(*pSongList);

	if (searchIndex != -1) {
		int success = deleteNodeByIndex(pSongList, searchIndex);
		if (success) {
			printf("Record successfully deleted!\n");
		}
		else {
			printf("Error!");
		}
	}
}

int isRatingValid(const int rating) {
	if (1 <= rating && rating <= 5) {
		return 1;
	}
	else {
		printf("Invalid rating, has to be between 1-5. Back to main menu.\n");
		return 0;
	}
}

int isTimesPlayedValid(const int timesPlayed) {
	if (timesPlayed >= 0) {
		return 1;
	}
	else {
		printf("Invalid amount of times played, has to be a positive number. Back to main menu.\n");
		return 0;
	}
}

int insertRecordAtFront(Node** pSongList, Record newData)
{
	int success = 0; // didn't allocate space; insert failed

	Node* pMem = makeNode(newData);

	if (pMem != NULL) // make sure space was allocated on heap
	{
		// yes, we have space for a node and it's initialized
		pMem->pNext = *pSongList; // *pSongList -> pHead
		pMem->pPrev = NULL;
		if (*pSongList != NULL) {
			(*pSongList)->pPrev = pMem;
		}
		*pSongList = pMem;

		success = 1;
	}

	return success;
}

int deleteNodeByIndex(Node** pSongList, int searchIndex)
{
	int deleted = 0;
	int index = 0;

	if (pSongList == NULL || *pSongList == NULL) {
		return 0;
	}

	Node* pCur = *pSongList;

	// we relying on short-circuit evaluation with &&
	while (pCur != NULL && index != searchIndex) {
		pCur = pCur->pNext; // go to the next node in sequence
		index++;
	}

	// we found the spot to delete (pCur) based on index
	if (pCur != NULL) {

		if (pCur->pPrev == NULL && pCur->pNext == NULL) {
			// only one element, reset list
			*pSongList = NULL;
		}
		else if (pCur->pPrev == NULL) {
			// deleting at the front
			pCur->pNext->pPrev = NULL;
			*pSongList = pCur->pNext;
		}
		else if (pCur->pNext == NULL) {
			// deleting at the end
			pCur->pPrev->pNext = NULL;
		}
		else {
			// deleting somewhere in the middle
			pCur->pPrev->pNext = pCur->pNext;
			pCur->pNext->pPrev = pCur->pPrev;
		}

		free(pCur);
		deleted = 1;
	}

	return deleted;
}

// ------------------------------------------------------------------------------
// private helper functions

static Node* makeNode(Record newData)
{
	Node* pMem = malloc(sizeof(Node)); // allocates around 42 bytes for the Node

	// we try to allocate space on the heap for a movie
	if (pMem != NULL) {
		// we allocated space for a Node successfully
		//  (*pMem).
		pMem->pNext = NULL;
		pMem->pPrev = NULL;
		strcpy(pMem->data.songTitle, newData.songTitle);
		strcpy(pMem->data.album, newData.album);
		strcpy(pMem->data.artist, newData.artist);
		strcpy(pMem->data.genre, newData.genre);
		pMem->data.timesPlayed = newData.timesPlayed;
		pMem->data.rating = newData.rating;
		pMem->data.songLength = newData.songLength;
	}

	return pMem;
}

static void printRecord(const Record* record, int songNr) {
	printf("[%d] Artist: %s, Album: %s, Title: %s, Length: %d:%d, Rating: %d, Times Played: %d\n",
		songNr,
		record->artist,
		record->album,
		record->songTitle,
		record->songLength.minutes,
		record->songLength.seconds,
		record->rating,
		record->timesPlayed
	);

	printf("\n");
}

static void displayRecords(Node* pSongList) {
	if (!pSongList) {
		printf("Playlist is empty!\n");
		return;
	}
	int index = 0;
	Node* pCur = pSongList;
	while (pCur != NULL) {
		printRecord(&pCur->data, index + 1);
		pCur = pCur->pNext;
		index++;
	}
}

static int displayRecordByArtist(Node* pSongList, const char* searchArtist) {
	int index = 0; // keep track of index to display song number in case multiple songs of same artist exist
	int cntr = 0; // keep track of how many songs found by this artist

	if (searchArtist[0] == '\0') {
		clearInputBuffer();
		printf("No artist given, return back to main menu.\n");
		return -1;
	}

	if (!pSongList) {
		printf("Playlist is empty!\n");
		return -1;
	}

	Node* pCur = pSongList;
	while (pCur != NULL) {
		if (strcmp(searchArtist, pCur->data.artist) == 0) { // if artist in current record equal to arg
			cntr++;
			printRecord(&pCur->data, index + 1);
		}
		pCur = pCur->pNext;
		index++;
	}

	if (cntr == 0) {
		printf("No records found for artist: %s!\n", searchArtist);
		return 0;
	}

	return cntr;
}

static int displayRecordByTitle(Node* pSongList, const char* searchTitle) {
	int index = 0; // keep track of index to display song number in case multiple songs with same title exist
	int cntr = 0; // keep track of how many songs found with this title

	if (searchTitle[0] == '\0') {
		clearInputBuffer();
		printf("No title given, return back to main menu.\n");
		return -1;
	}

	if (!pSongList) {
		printf("Playlist is empty!\n");
		return -1;
	}

	Node* pCur = pSongList;
	while (pCur != NULL) {
		if (strcmp(searchTitle, pCur->data.songTitle) == 0) { // if songTitle in current record equal to arg
			cntr++;
			printRecord(&pCur->data, index + 1);
		}
		pCur = pCur->pNext;
		index++;
	}

	if (cntr == 0) {
		printf("No records found for title: %s!\n", searchTitle);
		return 0;
	}

	return cntr;
}

static int getFirstIndexByArtist(Node* pSongList, const char* searchArtist)
{
	int index = 0;

	Node* pCur = pSongList;
	while (pCur != NULL) {
		if (strcmp(searchArtist, pCur->data.artist) == 0) { // if artist in current record equal to arg
			return index; // found; return the index of first occurrence
		}
		pCur = pCur->pNext;
		index++;
	}
	return -1; // not found
}

static int getFirstIndexByTitle(Node* pSongList, const char* searchTitle)
{
	int index = 0;

	Node* pCur = pSongList;
	while (pCur != NULL) {
		if (strcmp(searchTitle, pCur->data.songTitle) == 0) { // if title in current record equal to arg
			return index; // found; return the index of first occurrence
		}
		pCur = pCur->pNext;
		index++;
	}
	return -1; // not found
}

static Record getRecordByIndex(Node* pSongList, const int searchIndex)
{
	int index = 0;

	Node* pCur = pSongList;
	while (pCur != NULL) {
		if (index == searchIndex) {
			return pCur->data; // found; return the record
		}
		pCur = pCur->pNext;
		index++;
	}

	Record empty = (Record){ 0 };
	return empty; // not found
}

static int containsSymbol(const char* str, char symbol) {
	while (*str) {
		if (*str == symbol) {
			return 1; // found
		}
		str++;
	}
	return 0; // not found
}

static int isGreaterBasedOnSelectedMode(Record l, Record r, int sortMode)
{
	switch (sortMode) {
	case SORT_ARTIST:
		return strcmp(l.artist, r.artist) > 0;
	case SORT_ALBUM:
		return strcmp(l.album, r.album) > 0;
	case SORT_RATING:
		return l.rating > r.rating;
	case SORT_TIMES:
		return l.timesPlayed < r.timesPlayed;
	default:
		return 0;
	}
}

static void playSong(Node* pNode, int index)
{
	pNode->data.timesPlayed++;
	printRecord(&pNode->data, index + 1);
	Sleep(2000);
	system("cls");
}

static int askForSongByArtist(Node* pSongList)
{
	char searchArtist[FIELD_MAX_LENGTH];

	printf("\nEnter artist name for the record: ");
	int success = readString(searchArtist, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}

	int cntr = displayRecordByArtist(pSongList, searchArtist);

	if (cntr <= 0) {
		return -1;
	}

	int searchIndex = -1;

	if (cntr == 1) {
		// exact one song found for artist
		searchIndex = getFirstIndexByArtist(pSongList, searchArtist);
	}
	else {
		// multiple songs per artist, let user decide which one
		printf("More than one song found for this artist, enter song number: ");

		searchIndex = readInt() - 1; // song number -> index (-1)

		if (searchIndex < 0) {
			printf("Invalid song number.\n");
			return -1;
		}
	}

	return searchIndex;
}

static int askForSongByTitle(Node* pSongList)
{
	char searchTitle[FIELD_MAX_LENGTH];

	printf("\nEnter song title for the record: ");
	int success = readString(searchTitle, FIELD_MAX_LENGTH);
	if (success == -1) {
		return;
	}

	int cntr = displayRecordByTitle(pSongList, searchTitle);

	if (cntr <= 0) {
		return -1;
	}

	int searchIndex = -1;

	if (cntr == 1) {
		// exact one song found for title
		searchIndex = getFirstIndexByTitle(pSongList, searchTitle);
	}
	else if (cntr != -1) {
		// multiple songs with the same title, let user decide which one
		printf("More than one song found for this title, enter song number: ");

		searchIndex = readInt() - 1; // song number -> index (-1)

		if (searchIndex < 0) {
			printf("Invalid song number.\n");
			return -1;
		}
	}

	return searchIndex;
}

static int readInt() {
	int input;
	if (scanf("%d", &input) != 1) {
		clearInputBuffer();
		printf("Invalid input, back to main menu.\n");
		return -1;
	}
	clearInputBuffer();

	return input;
}

static int readString(char* newValue, size_t len) {
	if (!fgets(newValue, len, stdin)) {
		printf("Invalid input, back to main menu.\n");
		return -1;
	}
	stripNewline(newValue);
	if (newValue[0] == '\0') {
		printf("Input must not be empty, back to main menu.\n");
		return -1;
	}
	return 1;
}
