#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover [file].raw\n")
        return 1;
    }

    // Make file pointer
    FILE *input = fopen(argv[1], "r");

    // Allocate memory

    // Close all
    fclose(input);
    return 0;
}
