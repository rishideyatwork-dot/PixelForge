#include <stdio.h>
#include <math.h>
#include <stddef.h>
#include "processing.h"

// Inverts the brightness of an image
void image_invert(Image *image){

    // Check if the image exists
    if (image == NULL || image->data == NULL){
        return;
    }

    // Calculate the total number of pixels
    size_t total = (size_t)image->width * (size_t)image->height;

    // Invert every pixel
    for (size_t i = 0; i < total; i++){

        image->data[i] = 255 - image->data[i];
    }
}
// Adjusts the brightness of an image
void image_brightness(Image *image, int adjustment){

    // Check if the image exists
    if (image == NULL || image->data == NULL){
        return;
    }

    // Calculate total number of pixels
    size_t total = (size_t)image->width * (size_t)image->height;

    // Adjust every pixel
    for (size_t i = 0; i < total; i++){

        int new_value = image->data[i] + adjustment;

        // Prevent pixel values from going below 0
        if (new_value < 0){
            new_value = 0;
        }

        // Prevent pixel values from exceeding 255
        if (new_value > 255){
            new_value = 255;
        }

        // Store the adjusted pixel value
        image->data[i] = new_value;
    }
}
// Converts an image into black and white using a threshold
void image_threshold(Image *image, unsigned char threshold){

    // Check if the image exists
    if (image == NULL || image->data == NULL){
        return;
    }

    // Calculate the total number of pixels
    size_t total = (size_t)image->width * (size_t)image->height;

    // Process every pixel
    for (size_t i = 0; i < total; i++){

        // Check whether the pixel is above or below the threshold
        if (image->data[i] >= threshold){

            // Make the pixel white
            image->data[i] = 255;
        }
        else{

            // Make the pixel black
            image->data[i] = 0;
        }
    }
}
// Adjust image contrast
void image_contrast(Image *image, float factor){

    // Check if image exists
    if (image == NULL || image->data == NULL || !isfinite(factor)){
        return;
    }

    size_t total_pixels = (size_t)image->width * (size_t)image->height;

    // Loop through every pixel
    for (size_t i = 0; i < total_pixels; i++){

        // Apply contrast formula
        float new_pixel = (image->data[i] - 128) * factor + 128;

        // Prevent values below 0
        if (new_pixel < 0){
            new_pixel = 0;
        }

        // Prevent values above 255
        if (new_pixel > 255){
            new_pixel = 255;
        }

        // Store the new pixel value
        image->data[i] = (unsigned char)new_pixel;
    }
}
// Flip image horizontally
void image_flip_horizontal(Image *image){

    if (image == NULL || image->data == NULL){
        return;
    }

    // Loop through every row
    for (int y = 0; y < image->height; y++){

        // Only loop through half the width
        for (int x = 0; x < image->width / 2; x++){

            // Calculate current pixel index
            size_t left = (size_t)y * (size_t)image->width + (size_t)x;

            // Calculate opposite pixel index
            size_t right = (size_t)y * (size_t)image->width + (size_t)(image->width - 1 - x);

            // Swap pixels
            unsigned char temp = image->data[left];

            image->data[left] = image->data[right];

            image->data[right] = temp;
        }
    }
}
// Flip image vertically
void image_flip_vertical(Image *image){

    if (image == NULL || image->data == NULL){
        return;
    }

    // Loop through half the image height
    for (int y = 0; y < image->height / 2; y++){

        // Find the opposite row
        int opposite_y = image->height - 1 - y;

        // Loop through every column
        for (int x = 0; x < image->width; x++){

            // Calculate pixel indexes
            size_t top = (size_t)y * (size_t)image->width + (size_t)x;

            size_t bottom = (size_t)opposite_y * (size_t)image->width + (size_t)x;

            // Swap pixels
            unsigned char temp = image->data[top];

            image->data[top] = image->data[bottom];

            image->data[bottom] = temp;
        }
    }
}
