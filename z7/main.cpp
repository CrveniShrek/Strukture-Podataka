#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory* dirptr;
struct directory {
	char name[20];
	dirptr next;
	dirptr subdir;
};

typedef struct stack* st;
struct stack {
	dirptr el;
	st next;
};

void md(dirptr parent, char* name) {

	dirptr newdir = (dirptr)malloc(sizeof(struct directory));
	strcpy(newdir->name, name);
	newdir->next = NULL;
	newdir->subdir = NULL;

	if (parent->subdir == NULL) {
		parent->subdir = newdir;
	}
	else {
		dirptr temp = parent->subdir;
		while (temp->next != NULL) {
			temp = temp->next;
		}
		temp->next = newdir;
	}

	printf("Directory %s created under %s\n", name, parent->name);
}

void cd(st head, char* name) {

	st curr = head->next;
	dirptr sub = curr->el->subdir;

	while (sub != NULL) {
		if (strcmp(sub->name, name) == 0) {
			st newcurr = (st)malloc(sizeof(struct stack));
			head->next = newcurr;
			newcurr->el = sub;
			newcurr->next = curr;
			printf("Changed directory to %s\n", sub->name);
			return;
		}
		sub = sub->next;
	}
	
	printf("Directory %s not found under %s\n", name, curr->el->name);
}

void cd_back(st head) {

	if (head->next->next == NULL) {
		printf("Already at root directory\n");
		return;
	}

	st temp = head->next;
	head->next = temp->next;
	free(temp);

	printf("Changed directory back to %s\n", head->next->el->name);
}

void dir(dirptr parent) {

	dirptr temp = parent->subdir;

	if (temp == NULL) {
		printf("No subdirectories under %s\n", parent->name);
		return;
	}

	printf("Subdirectories under %s:\n", parent->name);
	while (temp != NULL) {
		printf("%s\n", temp->name);
		temp = temp->next;
	}
}

void main() {

	dirptr root = (dirptr)malloc(sizeof(struct directory));
	strcpy(root->name, "root");
	root->next = NULL;
	root->subdir = NULL;

	st head = (st)malloc(sizeof(struct stack));
	head->el = NULL;
	st rootel = (st)malloc(sizeof(struct stack));
	head->next = rootel;
	rootel->el = root;
	rootel->next = NULL;

	printf("1 - md (make directory)\n");
	printf("2 - cd (change directory)\n");
	printf("3 - cd.. (go back)\n");
	printf("4 - dir (list subdirectories)\n");
	printf("5 - exit (exit program)\n");

	int choice;
	while (1) {

		scanf("%d", &choice);
		switch (choice) {

		case 1: {//md
			char* name = (char*)malloc(sizeof(char) * 20);
			scanf("%s", name);
			md(head->next->el, name);
			break;
		}

		case 2: {//cd
			char* name = (char*)malloc(sizeof(char) * 20);
			scanf("%s", name);
			cd(head, name);
			break;
		}

		case 3: {//cd..
			cd_back(head);
			break;
		}

		case 4: {//dir
			dir(head->next->el);
			break;
		}

		case 5: {//exit
			printf("Exiting program\n");
			return;
		}
		}
	}
}