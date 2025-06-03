#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main (int argc, string argv[])
{
    // Get user input
    if (argc != 2)
    {
        printf("Provide a word.\n");
        return 1;
    }

    string text = argv[1];

    for (int i = 0, length = strlen(text); i < length; i++)
    {
        if (!isalpha(text[i])) // Is not !!!
        {
            printf("Not a letter.\n");
            return 2;
        }
    }

    // Iteratre through each element in string
    for (int i = 1, length = strlen(text); i < length; i++)
    {
        // Check if alphabetical
        if (text[i] < text[i - 1])
        {
            printf("No\n");
            return 0;
        }
    }

    // Print yes or no
    printf("Yes\n");
    return 0;
}
