#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// cand over\cand below
//           0 1 2 3
// 0         x x x x
// 1         x x x x
// 2         x x x x
// 3         x x x x

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates (index -> name of cand)
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        // These choices for each voter on candidate are different
        // rank_0, rank_1, rank_2
        // [cand,   cand,   cand] -> ranks
        // ranks[0] -> best candidate; ranks[-1] -> worst candidate
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    // Ranks is array with preference of candidate
    // Iterate each candidate
    for (cand = 0; cand < candidate_count; cand++)
    {
        // If candidate found
        if (strcmp(candidates[cand], name) == 0)
        {
            // Update ranks with preference and return true
            // For this candidate I have this preference
            // [rank_0=cand, rank_1=cand, ...]
            ranks[rank] = cand;
            return true;
        }
    }
    // If not found, don't update and return false
    return false;
}

// Update preferences given one voter's ranks
// Once for each voter, input is candidate ranks (preference of this candidate)
void record_preferences(int ranks[])
{
    // Iterate for each candidate (finding right one)
    for (int cand; cand < candidate_count; cand++)
    {
        // Iterate through each candidate rank in ranks[]
        // ranks[] for voter -> [rank_0=cand, rank_1=cand, ...]
        // candidate_count is size of this array
        for (int rank = 0; rank < candidate_count; rank++)
        {
            /*
                * How many people thinks this candidate[0][] is better than
                  candidate[][3] for example. -> Preference
                * ranks[0] -> best candidate; ranks[-1] -> worst candidate
                * Compare if candidate is this one in ranks[] array
                  and take it index of this array
            */
            int cand_prefer_index = ranks[rank]; // consider this rank
            int cand_number = cand; // consider this candidate

            // Check if cand is same as in rank for now
            // Finds candidate
            if (cand_prefer_index == cand_number)
            {

                // Update preference table ([row - cand][col - cand preference over this col])
                // Update entire row by one except that same candidate
                preferences[cand][] += 1
            }
        }
    }
    // TODO
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    // TODO
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    // TODO
    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    // TODO
    return;
}

// Print the winner of the election
void print_winner(void)
{
    // TODO
    return;
}
