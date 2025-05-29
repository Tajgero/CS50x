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
        print_row(i + 1, height - i); // Without i it is constant spaces in every row
    }
}


// Prints many bricks on each row
void print_row(int bricks, int spaces)
{
    // Print spaces (right-align) bricks dependent
    for (int i = spaces; i > 1; i--)
    {
        printf(" ");
    }

    // Print bricks
    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }

    // 2 spaces for gap
    printf("  ");

    // Print bricks
    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }

    // Make another row
    printf("\n");
}




// Ask for proper input
int get_positive_int(void)
{
    int height;
    do
    {
        height = get_int("Insert height of a Pyramid: \n");
        if (height < 1 || height > 8)
        {
            printf("Improper height of a Pyramid in input\n\n");
        }
    }
    while (height < 1 || height > 8);
    return height;
}
