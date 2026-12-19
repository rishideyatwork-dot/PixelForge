#include <stdio.h>
#include <stdlib.h>
#include "io.h"

// Loads a PGM image
Image *image_load(const char *filename){

    char format[3];
    int width;
    int height;
    int max_value;

    // Open the file
    FILE *file = fopen(filename, "r");

    if (file == NULL){
        printf("Error opening image file!\n");
        return NULL;
    }

    // Read image format
    if (fscanf(file, "%2s", format) != 1){
        fclose(file);
        return NULL;
    }

    // Check format
    if (format[0] != 'P' || format[1] != '2'){
        printf("Unsupported image format!\n");
        fclose(file);
        return NULL;
    }

    // Read dimensions
    if (fscanf(file, "%d %d", &width, &height) != 2 ||
        fscanf(file, "%d", &max_value) != 1){

        fclose(file);
        return NULL;
    }

    // Validate dimensions and pixel range
    if (width <= 0 || height <= 0 || max_value != 255){

        printf("Invalid image dimensions or pixel range!\n");
        fclose(file);
        return NULL;
    }

    // Create image
    Image *image = image_create(width, height);

    if (image == NULL){
        fclose(file);
        return NULL;
    }

    // Read pixel values
    for (int i = 0; i < width * height; i++){

        if (fscanf(file, "%hhu", &image->data[i]) != 1){

            printf("Error reading pixel data!\n");

            image_destroy(image);
            fclose(file);

            return NULL;
        }
    }

    // Close file
    fclose(file);

    return image;
}

// Saves an image to a PGM file
int image_save(const char *filename, Image *image){

    // Validate input pointers
    if (filename == NULL || image == NULL || image->data == NULL){
        return 0;
    }

    // Open the file in write mode
    FILE *pfile = fopen(filename, "w");

    // Check if the file opened successfully
    if (pfile == NULL){
        return 0;
    }

    // Write the PGM header
    fprintf(pfile, "P2\n");
    fprintf(pfile, "%d %d\n", image->width, image->height);
    fprintf(pfile, "255\n");

    // Write pixel values
    for (int y = 0; y < image->height; y++){

        for (int x = 0; x < image->width; x++){

            // Calculate the pixel's position in the 1D array
            int index = y * image->width + x;

            // Write the pixel value
            if (fprintf(pfile, "%d ", image->data[index]) < 0){

                fclose(pfile);
                return 0;
            }
        }

        // Move to the next row
        fprintf(pfile, "\n");
    }

    // Close the file and check for errors
    if (fclose(pfile) != 0){
        return 0;
    }

    // Return 1 if saving was successful
    return 1;
}
