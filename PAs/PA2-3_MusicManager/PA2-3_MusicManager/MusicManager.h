/*
 * Author: Micha Mettler
 * Date: 09/22/2025
 * Description: Digital Music Manager - Header file definitions.
 */

#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define FIELD_MAX_LENGTH 256

typedef struct {
	int minutes;
	int seconds;
} Duration;

typedef struct {
	char artist[FIELD_MAX_LENGTH];
	char album[FIELD_MAX_LENGTH];
	char songTitle[FIELD_MAX_LENGTH];
	char genre[FIELD_MAX_LENGTH];
	Duration songLength;
	int timesPlayed;
	int rating;
} Record;

enum RecordReflection { // reflection of Record to know which one to edit
	FIELD_ARTIST = 1,
	FIELD_ALBUM = 2,
	FIELD_SONG_TITLE = 3,
	FIELD_GENRE = 4,
	FIELD_SONG_LENGTH = 5,
};

enum SortModes {
	SORT_ARTIST = 1,
	SORT_ALBUM = 2,
	SORT_RATING = 3,
	SORT_TIMES = 4
};

typedef struct node
{
	Record data;
	struct node* pNext;
	struct node* pPrev;
} Node;

// The “load” command must read all records from a file called musicPlayList.csv
// into a dynamic doubly linked list.
void load(Node** pSongList);

// The “store” command writes the current records, in the dynamic doubly linked list, to
// the musicPlayList.csv file.The store will completely overwrite the previous
// contents in the file.
void store(Node* pSongList);

// The “display” command prints records to the screen. This command must support two
// methods, one of which is selected by the user :
// 1. Print all records.
// 2. Print all records that match an artist.
void display(Node* pSongList);

// The “edit” command must allow the user to find a record in the list by artist.If there
// are multiple records with the same artist, then your program must prompt the user
// which one to edit.The user may modify all of the attributes in the record.
void edit(Node* pSongList);

// The “rate” command must allow the user to assign a value of 1 – 5 to a song; 1 is the
// lowest rating and 5 is the highest rating. The rating will replace the previous rating.
void rate(Node* pSongList);

// The “play” command must allow the user to select a song, and must start “playing”
// each song in order from the current song. “Playing” the song for this assignment
// means displaying the contents of the record that represents the song for a short
// period of time, clearing the screen and showing the next record in the list, etc. This
// continues until all songs have been played.
void play(Node* pSongList);

// The “insert” command must prompt the user for the details of a new record. The
// prompt must request the artist name, album title, song title, genre, song length,
// number of times played, and rating. The new record must be inserted at the front of
/// the list.
void insert(Node** pSongList);

// The “delete” command must prompt the user for a song title, and remove the
// matching record from the list. If the song title does not exist, then the list remains
// unchanged.
void delete(Node** pSongList);

// The “sort” command must prompt the user for 4 different methods to sort the records
// in the list.These include :
// 1. Sort based on artist(A - Z)
// 2. Sort based on album title(A - Z)
// 3. Sort based on rating(1 - 5)
// 4. Sort based on times played(largest - smallest)
// Once a sort method is selected by the user, the sort must be performed on the
// records in the list.
void sort(Node** pSongList);

// The “shuffle” command must provide a random order in which the songs are played.
// This command must not modify the links in the list.
void shuffle(Node* pSongList);


// -- helper functions --

// Returns whether the rating is valid.
// 1 if valid, 0 if invalid.
int isRatingValid(const int rating);

// Returns whether times played is valid
// 1 if valid, 0 if invalid.
int isTimesPlayedValid(const int timesPlayed);

// Inserts record at front of linked list.
// 1 if successful, 0 if not.
int insertRecordAtFront(Node** pSongList, Record newData);

// Deletes Node of linked list based on index.
// 1 if successful, 0 if not.
int deleteNodeByIndex(Node** pSongList, int searchIndex);

// helper functions for I/O
void clearInputBuffer(void);
void stripNewline(char* str);

#endif