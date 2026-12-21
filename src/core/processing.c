#include <stdio.h>
#include <math.h>
#include <stddef.h>
#include "processing.h"

void image_invert(Image *image){

    if (image == NULL || image->data == NULL){
        return;
    }

    size_t total = (size_t)image->width * (size_t)image->height;

    for (size_t i = 0; i < total; i++){

        image->data[i] = 255 - image->data[i];
    }
}
void image_brightness(Image *image, int adjustment){

    if (image == NULL || image->data == NULL){
        return;
    }

    size_t total = (size_t)image->width * (size_t)image->height;

    for (size_t i = 0; i < total; i++){

        int new_value = image->data[i] + adjustment;

        if (new_value < 0){
            new_value = 0;
        }

        if (new_value > 255){
            new_value = 255;
        }

        image->data[i] = new_value;
    }
}
void image_threshold(Image *image, unsigned char threshold){

    if (image == NULL || image->data == NULL){
        return;
    }

    size_t total = (size_t)image->width * (size_t)image->height;

    for (size_t i = 0; i < total; i++){

        if (image->data[i] >= threshold){

            image->data[i] = 255;
        }
        else{

            image->data[i] = 0;
        }
    }
}
void image_contrast(Image *image, float factor){

    if (image == NULL || image->data == NULL || !isfinite(factor)){
        return;
    }

    size_t total_pixels = (size_t)image->width * (size_t)image->height;

    for (size_t i = 0; i < total_pixels; i++){

        float new_pixel = (image->data[i] - 128) * factor + 128;

        if (new_pixel < 0){
            new_pixel = 0;
        }

        if (new_pixel > 255){
            new_pixel = 255;
        }

        image->data[i] = (unsigned char)new_pixel;
    }
}
void image_flip_horizontal(Image *image){

    if (image == NULL || image->data == NULL){
        return;
    }

    for (int y = 0; y < image->height; y++){

        for (int x = 0; x < image->width / 2; x++){

            size_t left = (size_t)y * (size_t)image->width + (size_t)x;

            size_t right = (size_t)y * (size_t)image->width + (size_t)(image->width - 1 - x);

            unsigned char temp = image->data[left];

            image->data[left] = image->data[right];

            image->data[right] = temp;
        }
    }
}
void image_flip_vertical(Image *image){

    if (image == NULL || image->data == NULL){
        return;
    }

    for (int y = 0; y < image->height / 2; y++){

        int opposite_y = image->height - 1 - y;

        for (int x = 0; x < image->width; x++){

            size_t top = (size_t)y * (size_t)image->width + (size_t)x;

            size_t bottom = (size_t)opposite_y * (size_t)image->width + (size_t)x;

            unsigned char temp = image->data[top];

            image->data[top] = image->data[bottom];

            image->data[bottom] = temp;
        }
    }
}
