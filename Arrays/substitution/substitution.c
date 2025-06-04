#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Prototypes
int check_key(string key, int len);
int process_key(string key, int len);
string encrypt(string txt, string key);

// Main
int main(int argc, string argv[])
{
    // Check for key in argv
    if (argc != 2)
    {
        printf("Usage: ./substitution [key]\n");
        return 1;
    }

    string key = argv[1];      // Get key from input
    int len = strlen(argv[1]); // Get length

    // Checks if 26 alphabetical characters or is duplicated
    if (check_key(key, len) || process_key(key, len))
    {
        return 1;
    }

    // Ask for plaintext
    string plain = get_string("plaintext: ");

    // Encrypt by key
    string cipher = encrypt(plain, key);

    // Print ciphertext
    printf("ciphertext: %s\n", cipher);

    return 0;
}

// Checks if characters are only once
int process_key(string key, int len) // Len always == 26
{
    for (int i = 0; i < len - 1; i++)
    {
        key[i] = toupper(key[i]); // Make sure they exactly the same!!!
        for (int j = i + 1; j < len; j++)
        {
            key[j] = toupper(key[j]); // Make sure they exactly the same!!!
            if (key[i] == key[j])
            {
                printf("Duplicated characters in key.\n");
                return 1;
            }
        }
    }

    return 0;
}

// Encryption of a txt file with key
string encrypt(string txt, string key)
{
    int index_txt = 0; // Initialize index of a number in text A(65) -> 0; B(66) -> 1 ...
    for (int t = 0, len_txt = strlen(txt); t < len_txt; t++) // In txt for all letters
    {
        if (islower(txt[t]))
        {
            index_txt = txt[t] - 'a';
            txt[t] = key[index_txt];  // Index of a number in txt
            txt[t] = tolower(txt[t]); // Key characters are upper so I need to make them lower here
        }
        else if (isupper(txt[t]))
        {
            index_txt = txt[t] - 'A';
            txt[t] = key[index_txt]; // Index of a number in txt
        }
    }

    return txt;
}

// Checks if valid key
int check_key(string key, int len)
{
    for (int i = 0; i < len; i++)
    {
        // if character is a letter
        if (!isalpha(key[i]) || len != 26) // Check for length of 26 alphabetical characters in key
        {
            printf("Key must contain 26 alphabetical characters.\n");
            printf("Needs %i more characters in key.\n", 26 - len);
            return 1;
        }
    }

    return 0;
}
