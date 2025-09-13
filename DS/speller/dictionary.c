// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Choose number of buckets in hash table
const unsigned int N = 150;
int WORDS_DICT = 0; // Keep track of dictionary words

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Find hash value of a word
    int checked = hash(word);

    // Traverse through linked list in hash table
    for (node *ptr = table[checked]; ptr != NULL; ptr = ptr->next)
    {
        // Found
        if (strcasecmp(ptr->word, word) == 0)
        {
            return true;
        }
    }

    // Not found
    return false;
}

// Hashes word to a number (returns correct bucket for table)
unsigned int hash(const char *word)
{
    // // Another hash function - 26 buckets MAX, 6s stable
    // return toupper(word[0]) - 'A';

    // Hash function - buckets dependent, 70 in 6s, 250 in 0.03s
    int avg = 0; // counter
    for (int i = 0, n = strlen(word); i < n; i++)
    {
        avg += toupper(word[i]);
    }

    return (int) (avg * 0.6180339887) % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open dictionary
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false;
    }

    // Read each word in dictionary and do some work
    char word[LENGTH + 1]; // word buffer

    while (fscanf(file, "%s", word) != EOF) // gets formatted string (word) from file to a buffer in loop to EOF
    {
        WORDS_DICT++; // global value to keep track of words

        // Assign memory for word
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            return false;
        }

        // Copy word into node and set node to NULL
        strcpy(n->word, word);
        n->next = NULL;

        // Use hash func
        int bucket = hash(n->word);

        // Insert node to hash table 1. Node to first element 2. Set head to new node
        n->next = table[bucket];
        table[bucket] = n;
    }

    // Close dictionary
    fclose(file);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // From load() it keeps track of words
    return WORDS_DICT;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    int nodes = WORDS_DICT; // counter

    // For each table[index] hash table
    for (int index = 0; index < N; index++)
    {
        // New ptr to traverse, and trash to delete nodes
        node *ptr = table[index];
        node *trash = ptr;

        // Traversing ptr with trash
        while(ptr != NULL)
        {
            // Set next node to next one and delete trash node
            ptr = ptr->next;
            free(trash);
            nodes--;

            // Repoint trash to ptr for next node
            trash = ptr;
        }
    }

    if (nodes == 0)
    {
        return true; // When finished
    }
    else
    {
        return false; // When something not okay
    }
}
