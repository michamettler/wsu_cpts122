/*
 * Author: Micha Mettler
 * Date: 09/22/2025
 * Description: Digital Music Manager - main menu & loader.
 */

#define _CRT_SECURE_NO_WARNINGS

#include "MusicManager.h"
#include "TestMusicManager.h"

int main(int argc, char* argv[])
{
	printf("Executing Tests...\n");
	testInsert();
	testDelete();
	printf("\n\nMain Menu loading...\n");
	Sleep(5000);
	system("cls");

	int menu = 0;
	Node* pSongList = NULL;

	while (menu != 11) {
		int readSuccess;

		printf("\n--Digital Music Manager--\n");
		printf("[1] Load\n");
		printf("[2] Store\n");
		printf("[3] Display\n");
		printf("[4] Insert\n");
		printf("[5] Delete\n");
		printf("[6] Edit\n");
		printf("[7] Sort\n");
		printf("[8] Rate\n");
		printf("[9] Play\n");
		printf("[10] Shuffle\n");
		printf("[11] Exit\n");
		printf("Enter your choice: ");

		readSuccess = scanf("%d", &menu);
		if (!readSuccess) {
			clearInputBuffer();
			printf("Invalid input, please enter a number.\n");
			continue;
		}

		system("cls");

		switch (menu) {
		case 1: {
			load(&pSongList);
			break;
		}
		case 2: {
			store(pSongList);
			break;
		}
		case 3: {
			clearInputBuffer();
			display(pSongList);
			break;
		}
		case 4: {
			clearInputBuffer();
			insert(&pSongList);
			break;
		}
		case 5: {
			clearInputBuffer();
			delete(&pSongList);
			break;
		}
		case 6: {
			clearInputBuffer();
			edit(pSongList);
			break;
		}
		case 7: {
			clearInputBuffer();
			sort(&pSongList);
			break;
		}
		case 8: {
			clearInputBuffer();
			rate(pSongList);
			break;
		}
		case 9: {
			clearInputBuffer();
			play(pSongList);
			break;
		}
		case 10: {
			clearInputBuffer();
			shuffle(pSongList);
			break;
		}
		case 11:
			store(pSongList);
			printf("Goodbye!\n");
			break;
		default:
			printf("Invalid choice, please try again.\n");
			break;
		}
	}

	return 0;
}