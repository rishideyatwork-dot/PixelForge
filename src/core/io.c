#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "io.h"

// Reads a token and skips whitespace and comments
static int read_token(FILE *file, char *buffer, size_t size){

    int ch;
    size_t i = 0;

    // Skip whitespace and comments
    while ((ch = fgetc(file)) != EOF){

        if (isspace((unsigned char)ch)){
            continue;
        }

        if (ch == '#'){

            while ((ch = fgetc(file)) != EOF && ch != '\n'){
            }

            continue;
        }

        break;
    }

    if (ch == EOF){
        return 0;
    }

    // Read the token
    while (ch != EOF && !isspace((unsigned char)ch) && ch != '#'){

        if (i + 1 >= size){
            return 0;
        }

        buffer[i++] = (char)ch;

        ch = fgetc(file);
    }

    // Handle a comment immediately following a token
    if (ch == '#'){

        while ((ch = fgetc(file)) != EOF && ch != '\n'){
        }
    }

    buffer[i] = '\0';

    return 1;
}

// Reads and validates an integer token
static int read_integer(FILE *file, int *value){

    char token[64];
    char *end;

    if (!read_token(file, token, sizeof(token))){
        return 0;
    }

    errno = 0;

    long number = strtol(token, &end, 10);

    if (errno != 0 || *end != '\0' ||
        number < 0 || number > INT_MAX){

        return 0;
    }

    *value = (int)number;

    return 1;
}

// Loads a P2 PGM image
Image *image_load(const char *filename){

    if (filename == NULL){
        return NULL;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL){
        printf("Error opening image file!\n");
        return NULL;
    }

    char format[8];

    int width;
    int height;
    int max_value;

    // Read image format
    if (!read_token(file, format, sizeof(format)) ||
        format[0] != 'P' || format[1] != '2' || format[2] != '\0'){

        printf("Unsupported image format!\n");
        fclose(file);
        return NULL;
    }

    // Read image dimensions and maximum pixel value
    if (!read_integer(file, &width) ||
        !read_integer(file, &height) ||
        !read_integer(file, &max_value)){

        printf("Invalid PGM header!\n");
        fclose(file);
        return NULL;
    }

    // Validate image properties
    if (width <= 0 || height <= 0 ||
        max_value <= 0 || max_value > 255){

        printf("Invalid image dimensions or maximum pixel value!\n");
        fclose(file);
        return NULL;
    }

    // Create image
    Image *image = image_create(width, height);

    if (image == NULL){
        fclose(file);
        return NULL;
    }

    // Read pixel data
    for (size_t i = 0; i < (size_t)width * (size_t)height; i++){

        int pixel;

        if (!read_integer(file, &pixel) ||
            pixel > max_value){

            printf("Invalid pixel data!\n");

            image_destroy(image);
            fclose(file);

            return NULL;
        }

        // Scale pixel intensity to 0-255
        image->data[i] = (unsigned char)(
            (pixel * 255L + max_value / 2) / max_value
        );
    }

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
