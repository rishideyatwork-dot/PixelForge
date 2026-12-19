#include <stdio.h>
#include "processing.h"

// Inverts the brightness of an image
void image_invert(Image *image){

    // Check if the image exists
    if (image == NULL || image->data == NULL){
        return;
    }

    // Calculate the total number of pixels
    int total = image->width * image->height;

    // Invert every pixel
    for (int i = 0; i < total; i++){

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
    int total = image->width * image->height;

    // Adjust every pixel
    for (int i = 0; i < total; i++){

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
    int total = image->width * image->height;

    // Process every pixel
    for (int i = 0; i < total; i++){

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