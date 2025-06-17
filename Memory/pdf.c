#include <cs50.h>
#include <stdio.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
    // Check CLI
    if (argc != 2)
    {
        printf("Provide a file with extension.\n");
        return 1;
    }

    // Open file
    FILE *file = fopen(argv[1], "r");

    // Check if open correctly
    if (file == NULL)
        return 1;

    // Signatures
    uint8_t sig[] = {0x25, 0x50, 0x44, 0x46};

    // Create buffer for 4 bytes with unsigned integer for size of byte
    uint8_t buffer[4];

    // Read first 4 bytes from the file
    fread(buffer, sizeof(uint8_t), 4, file);

    // Check if first 4 bytes are for PDF files
    for (int i = 0; i < 4; i++)
    {
        // If not pdf
        if (sig[i] != buffer[i])
        {
            printf("No pdf\n");
            fclose(file);
            return 0;
        }
    }

    // Success
    printf("Yes pdf\n");
    fclose(file);
    return 0;
}
