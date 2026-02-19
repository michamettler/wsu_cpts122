#include "DoublyLinkedList.h"

int main(void) {
	printf("size of node: %d bytes\n", sizeof(Node));

	Contact c1 = { .name = "Micha Mettler", .email = "mettlermicha@gmail.com", .phone = "0797838121", .title = "Myself" },
		c2 = { .name = "Z", .email = "damarismettler@gmail.com", .phone = "0773621823", .title = "Sister" },
		c3 = { .name = "A", .email = "bla@gmail.com", .phone = "0773621823", .title = "Sister" },
		c4 = { .name = "B", .email = "bla@gmail.com", .phone = "0773621823", .title = "Sister" },
		c5 = { .name = "C", .email = "bla@gmail.com", .phone = "0773621823", .title = "Sister" },
		c6 = { .name = "D", .email = "bla@gmail.com", .phone = "0773621823", .title = "Sister" },
		temp = { .name = "", .email = "", .phone = "", .title = "" };
	Node* pHead = NULL; // list is currently unknown },

	Boolean success = FALSE;
	success = insertContactInOrder(&pHead, c1);
	success = insertContactInOrder(&pHead, c4);
	success = insertContactInOrder(&pHead, c6);
	success = insertContactInOrder(&pHead, c3);
	success = insertContactInOrder(&pHead, c2);
	success = insertContactInOrder(&pHead, c5);

	printList(pHead);

	success = deleteContact(pHead, c1);

	printList(pHead);

	success = editContact(pHead->pNext, temp);

	printList(pHead);

	return 0;
}