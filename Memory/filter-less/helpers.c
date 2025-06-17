#include "helpers.h"
#include "math.h"

// Prototype
void swap_pixel(RGBTRIPLE *a, RGBTRIPLE *b);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int blue = image[i][j].rgbtBlue;
            int green = image[i][j].rgbtGreen;
            int red = image[i][j].rgbtRed;

            int avg = round((blue + green + red) / 3.0);

            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            double blue = image[i][j].rgbtBlue;
            double green = image[i][j].rgbtGreen;
            double red = image[i][j].rgbtRed;

            // Set colors
            int blue_v = (int) round(0.272 * red + 0.534 * green + 0.131 * blue);
            int green_v = (int) round(0.349 * red + 0.686 * green + 0.168 * blue);
            int red_v = (int) round(0.393 * red + 0.769 * green + 0.189 * blue);
            if (blue_v > 255)
                blue_v = 255;
            if (green_v > 255)
                green_v = 255;
            if (red_v > 255)
                red_v = 255;

            // Change colors
            image[i][j].rgbtBlue = blue_v;
            image[i][j].rgbtGreen = green_v;
            image[i][j].rgbtRed = red_v;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // Last pixel
            RGBTRIPLE *pixel_1 = &image[i][j];
            RGBTRIPLE *pixel_2 = &image[i][width - j - 1];
            swap_pixel(pixel_1, pixel_2);
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // Blur algorithm kernel 3x3
    // Inside Pixel by Pixel initialize
    int sum_B; // Sum Blue
    int sum_G; // Sum Green
    int sum_R; // Sum blue
    int sum_n; // Neighbors

    // Take each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sum_B = 0; // Reset to zero
            sum_G = 0; // Reset to zero
            sum_R = 0; // Reset to zero
            sum_n = 0; // Reset to zero

            // 1. Check grid 3x3 centered on (i, j)
            for (int a = i - 1; a <= i + 1; a++)
            {
                for (int b = j - 1; b <= j + 1; b++)
                {
                    // 2. Check boundaries
                    if (a < 0 || b < 0 || a >= height || b >= width)
                        continue; // Next iteration

                    // 3. Sum average
                    sum_B += copy[a][b].rgbtBlue;
                    sum_G += copy[a][b].rgbtGreen;
                    sum_R += copy[a][b].rgbtRed;
                    sum_n++;
                }
            }

            // 4. Average and set color to pixel
            image[i][j].rgbtBlue = round(sum_B / (float) sum_n);
            image[i][j].rgbtGreen = round(sum_G / (float) sum_n);
            image[i][j].rgbtRed = round(sum_R / (float) sum_n);
        }
    }
    return;
}

// Swap pixel
void swap_pixel(RGBTRIPLE *a, RGBTRIPLE *b)
{
    RGBTRIPLE tmp = *a;
    *a = *b;
    *b = tmp;
}
