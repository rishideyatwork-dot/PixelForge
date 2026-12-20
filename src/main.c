#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "core/image.h"
#include "core/io.h"
#include "core/processing.h"


int main(void)
{
    // Display welcome message
    printf("=================================\n");
    printf("       WELCOME TO PIXELFORGE\n");
    printf("=================================\n\n");


    // Store input filename
    char input_filename[256];

    printf("Enter input image filename: ");

    if (scanf("%255s", input_filename) != 1)
    {
        printf("Invalid input!\n");
        return 1;
    }


    // Load input image
    Image *image = image_load(input_filename);

    if (image == NULL)
    {
        printf("Failed to load image!\n");
        return 1;
    }


    printf("\nImage loaded successfully!\n");
    printf("Width: %d pixels\n", image->width);
    printf("Height: %d pixels\n", image->height);


    // Calculate total number of pixels
    size_t total_pixels = (size_t)image->width * (size_t)image->height;


    // Allocate memory for original image pixels
    unsigned char *original_pixels = malloc(total_pixels);

    if (original_pixels == NULL)
    {
        printf("Memory allocation failed!\n");
        image_destroy(image);
        return 1;
    }


    // Copy original pixels
    memcpy(original_pixels, image->data, total_pixels);

    // Display original image
    printf("\nOpening original image...\n");
    image_view(image);


    int choice;

    // Main application loop
    while (1)
    {
        printf("\n========== PIXELFORGE MENU ==========\n");

        printf("1. Invert Image\n");
        printf("2. Adjust Brightness\n");
        printf("3. Apply Threshold\n");
        printf("4. Adjust Contrast\n");
        printf("5. Flip Horizontally\n");
        printf("6. Flip Vertically\n");
        printf("7. Save Image\n");
        printf("8. Reset Image\n");
        printf("9. Image Information\n");
        printf("10. Exit\n");
        printf("11. View Current Image\n");

        printf("=====================================\n");

        printf("Enter your choice: ");


        // Read user's choice
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            free(original_pixels);
            image_destroy(image);

            return 1;
        }


        // Execute selected operation
        switch (choice)
        {
            case 1:

                image_invert(image);

                printf("\nImage inverted successfully!\n");

                break;


            case 2:
            {
                int adjustment;

                printf("Enter brightness adjustment (-255 to 255): ");

                if (scanf("%d", &adjustment) != 1 ||
                    adjustment < -255 || adjustment > 255)
                {
                    printf("Invalid brightness adjustment!\n");
                    break;
                }

                image_brightness(image, adjustment);

                printf("Brightness adjusted successfully!\n");

                break;
            }


            case 3:
            {
                int threshold;

                printf("Enter threshold value (0 to 255): ");

                if (scanf("%d", &threshold) != 1 ||
                    threshold < 0 || threshold > 255)
                {
                    printf("Invalid threshold value!\n");
                    break;
                }

                image_threshold(image, (unsigned char)threshold);

                printf("Threshold applied successfully!\n");

                break;
            }


            case 4:
            {
                float factor;

                printf("Enter contrast factor: ");

                if (scanf("%f", &factor) != 1)
                {
                    printf("Invalid contrast factor!\n");
                    break;
                }

                if (!isfinite(factor)){
                    printf("Contrast factor must be finite!\n");
                    break;
                }

                image_contrast(image, factor);

                printf("Contrast adjusted successfully!\n");

                break;
            }


            case 5:

                image_flip_horizontal(image);

                printf("Image flipped horizontally!\n");

                break;


            case 6:

                image_flip_vertical(image);

                printf("Image flipped vertically!\n");

                break;


            case 7:
            {
                char output_filename[256];

                printf("Enter output filename: ");

                if (scanf("%255s", output_filename) != 1)
                {
                    printf("Invalid filename!\n");
                    break;
                }

                if (image_save(output_filename, image))
                {
                    printf("Image saved successfully!\n");
                }
                else
                {
                    printf("Failed to save image!\n");
                }

                break;
            }


            case 8:

                // Restore original image pixels
                memcpy(image->data, original_pixels, total_pixels);

                printf("Image restored to original state!\n");

                break;


            case 9:

                printf("\n========== IMAGE INFORMATION ==========\n");

                printf("Width: %d pixels\n", image->width);
                printf("Height: %d pixels\n", image->height);
                printf("Total pixels: %zu\n", total_pixels);

                printf("========================================\n");

                break;


            case 10:

                printf("\nExiting PixelForge...\n");

                free(original_pixels);
                image_destroy(image);

                printf("Thank you for using PixelForge!\n");

                return 0;

            case 11:
                // Show the current in-memory image, including all edits so far.
                printf("\nOpening processed image...\n");
                if (!image_view(image)){
                    printf("Could not display current image.\n");
                }
                break;


            default:

                printf("Invalid operation selected!\n");

                break;
        }
    }

    return 0;
}
