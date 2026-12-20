#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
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
    if (filename == NULL || image == NULL || image->data == NULL ||
        image->width <= 0 || image->height <= 0 ||
        (size_t)image->width > SIZE_MAX / (size_t)image->height){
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
            size_t index = (size_t)y * (size_t)image->width + (size_t)x;

            // Write the pixel value
            if (fprintf(pfile, "%d ", image->data[index]) < 0){

                fclose(pfile);
                return 0;
            }
        }

        // Move to the next row
        if (fprintf(pfile, "\n") < 0){
            fclose(pfile);
            return 0;
        }
    }

    // Close the file and check for errors
    if (fclose(pfile) != 0){
        return 0;
    }

    // Return 1 if saving was successful
    return 1;
}
// Writes a 32-bit number in little-endian format
static void write_int(FILE *file, unsigned int value)
{
    fputc(value & 0xFF, file);
    fputc((value >> 8) & 0xFF, file);
    fputc((value >> 16) & 0xFF, file);
    fputc((value >> 24) & 0xFF, file);
}

// Writes a 16-bit number in little-endian format
static void write_short(FILE *file, unsigned short value)
{
    fputc(value & 0xFF, file);
    fputc((value >> 8) & 0xFF, file);
}

// Displays the image using Windows image viewer
int image_view(const Image *image)
{
    // Check if image is valid
    if (image == NULL || image->data == NULL)
    {
        printf("Invalid image!\n");
        return 0;
    }

    // BMP stores dimensions and file sizes in 32-bit fields; reject overflow
    // before calculating row or file sizes.
    if (image->width <= 0 || image->height <= 0 ||
        (uint64_t)image->width * 3 + 3 > UINT32_MAX ||
        (((uint64_t)image->width * 3 + 3) & ~(uint64_t)3) * (uint64_t)image->height > UINT32_MAX - 54){
        printf("Image is too large to preview as BMP!\n");
        return 0;
    }

    // Create the temporary BMP only after dimensions are known to be safe.
    FILE *file = fopen("preview.bmp", "wb");
    if (file == NULL)
    {
        printf("Could not create preview!\n");
        return 0;
    }
    int row_size = (image->width * 3 + 3) & ~3;

    // Calculate total file size
    unsigned int file_size = 54 + row_size * image->height;

    // BMP file header
    int write_ok = fputc('B', file) != EOF && fputc('M', file) != EOF;
    write_int(file, file_size);
    write_int(file, 0);
    write_int(file, 54);

    // BMP information header
    write_int(file, 40);
    write_int(file, image->width);
    write_int(file, image->height);
    write_short(file, 1);
    write_short(file, 24);
    write_int(file, 0);
    write_int(file, row_size * image->height);
    write_int(file, 2835);
    write_int(file, 2835);
    write_int(file, 0);
    write_int(file, 0);

    // Calculate padding bytes
    int padding = row_size - image->width * 3;

    // Write image pixels from bottom to top.
    for (int y = image->height - 1; y >= 0; y--)
    {
        for (int x = 0; x < image->width; x++)
        {
            // Get pixel value
            unsigned char pixel = image->data[(size_t)y * (size_t)image->width + (size_t)x];

            // Write grayscale pixel (Blue, Green, Red)
            if (fputc(pixel, file) == EOF || fputc(pixel, file) == EOF || fputc(pixel, file) == EOF){
                write_ok = 0;
            }
        }

        // Add padding at the end of each row
        for (int i = 0; i < padding; i++)
        {
            if (fputc(0, file) == EOF){
                write_ok = 0;
            }
        }
    }

    // Check header writes too; fclose alone does not report earlier stream errors.
    if (ferror(file)){
        write_ok = 0;
    }

    // Close BMP file
    if (fclose(file) != 0 || !write_ok)
    {
        printf("Error saving preview!\n");
        return 0;
    }

    // Open BMP using Windows default image viewer
    if (system("start \"\" \"preview.bmp\"") != 0)
    {
        printf("Could not open image viewer!\n");
        return 0;
    }

    return 1;
}
