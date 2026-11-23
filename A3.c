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
		name[strcspn(name, "\n")] = 0; // Remove newline character
		insertSorted(bigList, name);
		int bucket = hash(name);
		insertSorted(&hashTable[bucket], name);
	}

	fclose(fp);
}

Node* searchLinkedList(char* searchName,
	Node* linkedList,
	int* comparisonCount)
{
	*comparisonCount = 0;

	while (linkedList != NULL)
	{
		(*comparisonCount)++;

		int result = strcmp(searchName, linkedList->name);

		if (result == 0)
		{
			return linkedList;
		}

		if (result < 0)
		{
			return NULL;
		}

		linkedList = linkedList->next;
	}

	return NULL;
}

void searchForNameTwice(char* searchName,
	Node* bigList,
	Node* hashTable[],
	int comparisonCount[2])
{


	Node* foundList =
		searchLinkedList(searchName,
			bigList,
			&comparisonCount[0]);


	int bucket = hash(searchName);

	Node* foundBucket =
		searchLinkedList(searchName,
			hashTable[bucket],
			&comparisonCount[1]);


	if (foundList != NULL)
	{
		printf("\n%s found in linked list using %d comparisons\n",
			searchName,
			comparisonCount[0]);
	}
	else
	{
		printf("\n%s not found in linked list using %d comparisons\n",
			searchName,
			comparisonCount[0]);
	}

	if (foundBucket != NULL)
	{
		printf("%s found in hash table bucket using %d comparisons\n",
			searchName,
			comparisonCount[1]);
	}
	else
	{
		printf("%s not found in hash table bucket using %d comparisons\n",
			searchName,
			comparisonCount[1]);
	}
}

void freeList(Node* head)
{
	Node* temp;

	while (head != NULL)
	{
		temp = head;
		head = head->next;

		free(temp->name);
		free(temp);
	}
}
int main()
{
	Node* bigList = NULL;
	Node* hashTable[TABLE_SIZE];
	int totalSearches = 0;
	int totalListComparisons = 0;
	int totalBucketComparisons = 0;
	int comparisonCount[2];

	for (int i = 0; i < TABLE_SIZE; i++)
	{
		hashTable[i] = NULL;
	}

	loadNames("names.txt", &bigList, hashTable);

	char searchName[100];

	while (1)
	{
		printf("\nEnter a name to search (or quit): ");

		fgets(searchName, sizeof(searchName), stdin);
		if (strchr(searchName, '\n') == NULL)
		{
			int c;
			while ((c = getchar()) != '\n' && c != EOF);
		}

		searchName[strcspn(searchName, "\n")] = '\0';

		if (strcmp(searchName, "quit") == 0)
		{
			break;
		}

		searchForNameTwice(searchName,
			bigList,
			hashTable,
			comparisonCount);

		totalSearches++;

		totalListComparisons += comparisonCount[0];

		totalBucketComparisons += comparisonCount[1];
	}
	printf("\n\n\n");

	printf("Total searches: %d\n",
		totalSearches);

	printf("Total linked list comparisons: %d\n",
		totalListComparisons);

	printf("Total hash table comparisons: %d\n",
		totalBucketComparisons);

	freeList(bigList);

	for (int i = 0; i < TABLE_SIZE; i++)
	{
		freeList(hashTable[i]);
	}

	return 0;
}

