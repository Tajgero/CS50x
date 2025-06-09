#include <cs50.h>
#include <stdio.h>

typedef struct
{
    string name;
    int votes;
} candidate;

int main(void)
{
    // Number of candidates
    const int n = 3;

    // Creating array with candidate DS
    candidate candidates[n];

    // Populate array
    for (int i = 0; i < n; i++)
    {
        candidates[i].name = get_string("Name of a candidate: ");
        candidates[i].votes = get_int("Votes: ");
    }

    // Calculate best candidate
    int highest_vote = 0;
    string best = "None";
    for (int i = 0; i < n; i++)
    {
        if (candidates[i].votes > highest_vote)
        {
            highest_vote = candidates[i].votes;
            best = candidates[i].name;
        }
    }

    // Print best candidate
    printf("Best is: %s with %i\n", best, highest_vote);
}
