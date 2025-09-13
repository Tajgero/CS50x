// Linked list

#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 2

typedef struct node
{
    char *phrase;
    struct node *next;
} node;

// Prototypes
bool unload(node *list);
void visualizer(node *list);

int main(void)
{
    // Add head node pointer to first linked list
    node *head = NULL;

    for (int i = 0; i < SIZE; i++)
    {
        // Allocate memory
        node *n = malloc(sizeof(node));
        if (n == NULL)
            return 1;

        // Populate node with values
        n->phrase = get_string("Phrase: ");

        /*
        *  Preprend node to list
        *  First step is setting head on next node
        *  (head points towards previous node)
        *  Second step switches head to 1st node
        *  If head is NULL then it is last node
        */
        head = n->next;
        head = n;

        // Visualizer
        visualizer(head);
    }

    // Print phrases
    // Iterate over nodes in list
    int i = 0;
    for (node *ptr = head; ptr != NULL; ptr = ptr->next)
    {
        printf("Node: %i, Phrase: %s\n", i, ptr->phrase);
        i++;
    }

    // Free nodes
    if (!unload(head))
    {
        printf("Error freeing the list.\n");
        return 1;
    }

    printf("Freed the linked list.\n");
    return 0;
}

bool unload(node *list)
{
    // Frees all linked nodes
    // New ptr to traverse
    node *ptr = list;

    // Swap method with list and ptr
    while(ptr != NULL)
    {
        // Set next node in list
        ptr = list->next;
        free(list);

        // Repoint list to ptr for next node
        list = ptr;
    }

    return true;
}

void visualizer(node *list)
{
    printf("\n+-- List Visualizer --+\n\n");
    while (list != NULL)
    {
        printf("Location %p\nPhrase: \"%s\"\nNext: %p\n\n", list, list->phrase, list->next);
        list = list->next;
    }
    printf("+---------------------+\n\n");

    return;
}
