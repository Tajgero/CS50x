#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    char *phrase;
    struct node *next;
} node;

// Hash table
node *table[26];

// Prototypes
int hash(char *phrase);
bool unload(node *list);
void visualizer(node *list);

int main(void)
{
    // Add items
    for (int i = 0; i < 3; i++)
    {
        char *phrase = get_string("Phrase: ");

        // Find phrase bucket
        int bucket = hash(phrase);
        printf("%s hashes to %i\n", phrase, bucket);
    }
}


// Return correct bucket for given phrase
int hash(char *phrase)
{
    // Returns 0-25, depending on the first char of the phrase
    return toupper(phrase[0]) - 'A';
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
