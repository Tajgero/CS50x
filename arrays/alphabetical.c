#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main (int argc, string argv[])
{
    // Get user input
    string text = argv[1];

    // Iteratre through each element in string
    for (int i = 1, length = strlen(text); i < length; i++)
    {
        // Check if alphabetical
        if (text[i] < text[i - 1])
        {
            printf("No\n");
            return 1;
        }
    }

    // Print yes or no
    printf("Yes\n");
    return 0;
}
