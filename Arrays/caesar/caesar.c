#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Prototypes
int get_positive_key(int argc, string argv[]);
string encrypt(string txt, int n);

// Main
int main(int argc, string argv[])
{
    // Get proper key or usage
    int key = get_positive_key(argc, argv);

    // Exception handle without or improper key
    if (key == -1)
    {
        printf("Usage: ./caesar [key]\n");
        return 1;
    }
    else if (key == -2)
    {
        printf("Use proper key to encrypt message\n\n");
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

// Getting positive key value
int get_positive_key(int argc, string argv[])
{
    // Check for key
    if (argc != 2)
    {
        return -1;
    }

    // Check for only digit numbers
    for (int i = 0, len = strlen(argv[1]); i < len; i++)
    {
        if ((!isdigit(argv[1][i])) == 1)
        {
            return -1;
        }
    }

    // Get digit: (string) -> (int)
    int key = atoi(argv[1]);

    if (key < 1)
    {
        return -2;
    }

    return key;
}

// Encryption of a txt file with n = key
string encrypt(string txt, int n)
{
    int index = 0;
    // For each character index in the plaintext:
    for (int i = 0, len = strlen(txt); i < len; i++)
    {
        // Rotate the character if it's a letter
        if (isalpha(txt[0]))
        {
            // Get index A,a -> 0; B,b -> 1 ...
            if (islower(txt[i]))
            {
                index = txt[i] - 'a';
                txt[i] = (index + n) % 26 + 'a';
            }
            else if (isupper(txt[i]))
            {
                index = txt[i] - 'A';
                txt[i] = (index + n) % 26 + 'A';
            }
        }
    }

    return txt;
}
