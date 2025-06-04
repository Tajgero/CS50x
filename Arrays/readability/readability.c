#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// Prototypes
double compute_grade(string txt);
// double round(double x);
// int isspace(char c);
// int ispunct(char c);

int main(void)
{
    // Prompt for text input
    string text = get_string("Text: ");

    // Coleman-Liau index computing
    int grade = round(compute_grade(text));

    // Output grade level
    if (grade >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else
    {
        printf("Grade %i\n", grade);
    }
}

// Function to calculate grade level from Coleman-Liau index
double compute_grade(string txt) // index = 0.0588 * L - 0.296 * S - 15.8
{
    int L = 0; // Letters
    int S = 0; // Sentences
    int W = 1; // Words --> white character + 1 --> This many words

    // First, let's score some letters in txt and sentences in txt
    for (int i = 0, len = strlen(txt); i < len; i++)
    {
        if (txt[i] == '.' || txt[i] == '?' || txt[i] == '!') // Sentences count
        {
            S++;
        }
        else if (isspace(txt[i])) // Words count
        {
            W++;
        }
        else if (isalpha(txt[i])) // Letters count
        {
            L++;
        }
    }

    // Secondly, score some avarage numbers
    double ML = (L / (double) W) * 100;
    double MS = (S / (double) W) * 100;

    // Return index
    double index = 0.0588 * ML - 0.296 * MS - 15.8;

    return index;
}
