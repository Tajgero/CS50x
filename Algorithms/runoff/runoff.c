#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max voters and candidates
#define MAX_VOTERS 100
#define MAX_CANDIDATES 9

// preferences[i][j] is jth preference for voter i
int preferences[MAX_VOTERS][MAX_CANDIDATES];

// Voter\preference
//       0 1 2
// 0     x x x
// 1     x x x
// 2     x x x
// 3     x x x

// Candidates have name, vote count, eliminated status
typedef struct
{
    string name;
    int votes;
    bool eliminated;
} candidate;

// Array of candidates
candidate candidates[MAX_CANDIDATES];

// Numbers of voters and candidates
int voter_count;
int candidate_count;

// Function prototypes
bool vote(int voter, int rank, string name);
void tabulate(void);
bool print_winner(void);
int find_min(void);
bool is_tie(int min);
void eliminate(int min);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: runoff [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX_CANDIDATES)
    {
        printf("Maximum number of candidates is %i\n", MAX_CANDIDATES);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
        candidates[i].eliminated = false;
    }

    voter_count = get_int("Number of voters: ");
    if (voter_count > MAX_VOTERS)
    {
        printf("Maximum number of voters is %i\n", MAX_VOTERS);
        return 3;
    }

    // Keep querying for votes
    for (int i = 0; i < voter_count; i++)
    {

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            // Record vote, unless it's invalid
            if (!vote(i, j, name))
            {
                printf("Invalid vote.\n");
                return 4;
            }
        }

        printf("\n");
    }

    // Keep holding runoffs until winner exists
    while (true)
    {
        // Calculate votes given remaining candidates
        tabulate();

        // Check if election has been won
        bool won = print_winner();
        if (won)
        {
            break;
        }

        // Eliminate last-place candidates
        int min = find_min();
        bool tie = is_tie(min);

        // If tie, everyone wins
        if (tie)
        {
            for (int i = 0; i < candidate_count; i++)
            {
                if (!candidates[i].eliminated)
                {
                    printf("%s\n", candidates[i].name);
                }
            }
            break;
        }

        // Eliminate anyone with minimum number of votes
        eliminate(min);

        // Reset vote counts back to zero
        for (int i = 0; i < candidate_count; i++)
        {
            candidates[i].votes = 0;
        }
    }
    return 0;
}

// Record preference if vote is valid (voter, rank and candidate already in loop)
bool vote(int voter, int rank, string name)
{
    for (int cand = 0; cand < candidate_count; cand++)
    {
        // Candidate found
        if (strcmp(candidates[cand].name, name) == 0)
        {
            // Update preference table for candidate index
            preferences[voter][rank] = cand;
            return true;
        }
    }
    // Candidate not found
    return false;
}

// Tabulate votes for non-eliminated candidates
// (Look at all of the voters’ preferences and compute the current vote totals,
// by looking at each voter’s top choice candidate who hasn’t yet been eliminated)
void tabulate(void)
{
    // For candidate in column in preferences (runoffs)
    for (int run = 0, cand; run < voter_count; run++)
    {
        // Candidate index
        cand = preferences[run][0]; // First column

        // If first preference has been eliminated
        if (candidates[cand].eliminated == true)
            cand = preferences[run][1]; // Second column

        // If second preference has been eliminated
        if (candidates[cand].eliminated == true)
            cand = preferences[run][2]; // Third column

        // Add one vote
        candidates[cand].votes++;
    }
    return;
}

// Print the winner of the election, if there is one
bool print_winner(void)
{
    // Iterate through each candidate
    for (int cand = 0; cand < candidate_count; cand++)
    {
        // If more than half of the votes
        if (candidates[cand].votes > voter_count / 2)
        {
            printf("%s\n", candidates[cand].name);
            return true;
        }
    }
    // No one won yet
    return false;
}

// Return the minimum number of votes any remaining candidate has
int find_min(void)
{
    // Iterate through each candidate and find minimum votes
    int minimum = voter_count; // Ensures dynamic MAX value
    for (int cand = 0; cand < candidate_count; cand++)
    {
        // If candidate has less than minimum and not eliminated, save it
        if (candidates[cand].votes < minimum && !candidates[cand].eliminated)
            minimum = candidates[cand].votes;
    }
    return minimum;
}

// Return true if the election is tied between all candidates, false otherwise
bool is_tie(int min)
{
    // Iterate through each candidates
    for (int cand = 0; cand < candidate_count; cand++)
    {
        // If not equal, then not tie
        if (candidates[cand].votes != min && !candidates[cand].eliminated)
            return false;
    }
    return true;
}

// Eliminate the candidate (or candidates) in last place
void eliminate(int min)
{
    // Iterate through each candidates
    for (int cand = 0; cand < candidate_count; cand++)
    {
        // If candidate(s) has/have minimum votes
        if (candidates[cand].votes == min && !candidates[cand].eliminated)
            candidates[cand].eliminated = true;
    }
}
