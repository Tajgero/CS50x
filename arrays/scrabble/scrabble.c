#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Prototypes for each A-Z letter
int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
int compute_score(string word);

int main (void)
{
    // Prompt the user for two words
    string p1 = get_string("Player 1 word: \n");
    string p2 = get_string("Player 2 word: \n");

    // Score of each word
    int score1 = compute_score(p1);
    int score2 = compute_score(p2);

    // Print the winner
    if (score1 > score2)
    {
        printf("Player 1 is a winner!\n");
    }
    else if (score1 == score2)
    {
        printf("Tie!\n");
    }
    else
    {
        printf("Player 2 is a winner\n");
    }
}

int compute_score(string word)
{
    int score = 0;
    int index_points = 0;
    // Compute scores
    for (int i = 0, len = strlen(word); i < len; i++)
    {
        if (islower(word[i]))
        {
            word[i] = toupper(word[i]); // If char is lower -> upper
        }

        // Assign scores: A -> 65 (index A as 0 for POINTS array and so on...)
        index_points = POINTS(word[i] - 'A')

        if (index_points > 'A' && index_points < 'Z') // If is in alphabet
        {
            score += index_points;
        }
    }
    return score;
}
