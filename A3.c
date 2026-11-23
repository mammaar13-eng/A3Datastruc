#pragma warning(disable: 4996)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 127

typedef struct Node
{
	char* name;
	struct Node *next;
} Node;

Node *createNode(char* name)
{
	Node *newNode = malloc(sizeof(Node));
	if (newNode == NULL)
	{
		fprintf(stderr, "Memory allocation failed\n");
		exit(EXIT_FAILURE);
	}
	newNode->name = malloc(strlen(name) + 1);
	if (newNode->name == NULL)
	{
		free(newNode);
		fprintf(stderr, "Memory allocation failed\n");
		exit(EXIT_FAILURE);
	}
	strcpy(newNode->name, name);
	newNode->next = NULL;
	return newNode;
}
unsigned int hash(char* name)
{
	unsigned int sum = 0; 
	while (*name != '\0')
	{
		sum += *name;
		name++;
	}
	return sum % TABLE_SIZE;
}
void insertSorted(Node** head, char* name)
{
	Node* newNode = createNode(name);

	if (*head == NULL ||
		strcmp(name, (*head)->name) < 0)
	{
		newNode->next = *head;
		*head = newNode;
		return;
	}

	Node* current = *head;

	while (current->next != NULL &&
		strcmp(current->next->name, name) < 0)
	{
		current = current->next;
	}

	newNode->next = current->next;
	current->next = newNode;
}

void loadNames(char* fileName, Node** bigList, Node* hashTable[])
{
	FILE* fp = fopen(fileName, "r");

	if (fp == NULL)
	{
		printf("Could not open file.\n");
		return;
	}

	char name[100];

	while (fgets(name, sizeof(name), fp) != NULL)
	{

	}

	fclose(fp);
}


int main()
{
	Node *bigList = NULL;
	Node *hashTable[TABLE_SIZE];
	for (int i = 0; i < TABLE_SIZE; i++)
	{
		hashTable[i] = NULL;
	}
	printf("Program started\n");
	return 0;
}

