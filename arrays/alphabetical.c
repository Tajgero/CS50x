#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main (void)
{
    // Get user input
    string text = get_string("Input: \n");

    // Iteratre through each element in string
    for (int i = 0, length = strlen(text); i < length; i++)
    {
        printf("%c %i", text[i], text[i]);
    }
    printf("\n");
        // Check if alphabetical

    // Print yes or no
}
