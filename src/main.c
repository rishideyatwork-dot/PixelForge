#include <stdio.h>
#include <stdlib.h>

#include "core/image.h"
#include "core/io.h"
#include "core/processing.h"


int main(void){

    // Display application welcome message
    printf("=================================\n");
    printf("       WELCOME TO PIXELFORGE\n");
    printf("=================================\n\n");


    // Variable to store the input filename
    char input_filename[256];

    // Ask the user for an input image
    printf("Enter input image filename: ");

    if (scanf("%255s", input_filename) != 1){
        printf("Invalid input!\n");
        return 1;
    }


    // Load the image into memory
    Image *image = image_load(input_filename);

    // Check if image loading was successful
    if (image == NULL){
        printf("Failed to load image!\n");
        return 1;
    }

    printf("\nImage loaded successfully!\n");
    printf("Width: %d pixels\n", image->width);
    printf("Height: %d pixels\n", image->height);


    // Display available image processing operations
    printf("\n=================================\n");
    printf("       IMAGE OPERATIONS\n");
    printf("=================================\n");

    printf("1. Invert Image\n");
    printf("2. Adjust Brightness\n");
    printf("3. Apply Threshold\n");

    printf("\nChoose an operation: ");


    // Variable to store user's choice
    int choice;

    if (scanf("%d", &choice) != 1){
        printf("Invalid choice!\n");
        image_destroy(image);
        return 1;
    }


    // Execute the selected operation
    switch(choice){

        case 1:

            // Invert image brightness
            image_invert(image);

            printf("\nImage inverted successfully!\n");

            break;


        case 2: {

            // Variable to store brightness adjustment
            int adjustment;

            printf("Enter brightness adjustment (-255 to 255): ");

            if (scanf("%d", &adjustment) != 1 ||
                adjustment < -255 || adjustment > 255){

                printf("Invalid brightness adjustment!\n");
                image_destroy(image);
                return 1;
            }

            // Apply brightness adjustment
            image_brightness(image, adjustment);

            printf("\nBrightness adjusted successfully!\n");

            break;
        }


        case 3: {

            // Variable to store threshold value
            int threshold;

            printf("Enter threshold value (0 to 255): ");

            if (scanf("%d", &threshold) != 1 ||
                threshold < 0 || threshold > 255){

                printf("Invalid threshold value!\n");
                image_destroy(image);
                return 1;
            }

            // Apply threshold operation
            image_threshold(image, (unsigned char)threshold);

            printf("\nThreshold applied successfully!\n");

            break;
        }


        default:

            printf("\nInvalid operation selected!\n");

            image_destroy(image);

            return 1;
    }


    // Variable to store output filename
    char output_filename[256];

    printf("\nEnter output filename: ");

    if (scanf("%255s", output_filename) != 1){
        printf("Invalid filename!\n");
        image_destroy(image);
        return 1;
    }


    // Save the processed image
    if (image_save(output_filename, image)){

        printf("\nImage saved successfully!\n");

    }
    else{

        printf("\nFailed to save image!\n");

        image_destroy(image);

        return 1;
    }


    // Release dynamically allocated memory
    image_destroy(image);


    // Display completion message
    printf("\n=================================\n");
    printf("       PIXELFORGE COMPLETE\n");
    printf("=================================\n");

    return 0;
}