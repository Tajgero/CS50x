#include <cs50.h>
#include <stdio.h>

// Placeholders
int get_positive_int(void);
void print_row(int bricks, int spaces);


// Main function
int main(void)
{
    int height = get_positive_int();
    for (int i = 0; i < height; i++)
    {
        print_row(i + 1, height);
    }
}


// Prints many bricks on each row
void print_row(int bricks, int spaces)
{
    // Print bricks
    for (int i = 0; i < bricks; i++)
    {
        // Print spaces (right-align) bricks dependent
        for (int x = spaces; x > 0; x--)
        {
            printf(" ");
        }
        printf("#");
    }
    printf("\n");
}






// Ask for proper input
int get_positive_int(void)
{
    int height;
    do
    {
        height = get_int("Insert height of a Pyramid: \n");
        if (height < 1)
        {
            printf("Improper height of a Pyramid in input\n\n");
        }
    }
    while (height < 1);
    return height;
}
