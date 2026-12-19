#include <stdlib.h>
#include "image.h"

Image *image_create(int width, int height){
    //Allocating memory for Image struct
    Image *image = malloc(sizeof(Image));
    //Checking if malloc Failed
    if (image == NULL){
        return NULL;
    }
    //Filling the data
    image->width = width;
    image->height = height;
    image->channels = 1;
    //Allocating and Zeroing the Pixel Buffer
    image->data = calloc(width * height, sizeof(unsigned char));
    //preventing memory leak
    if (image->data == NULL){
        free(image);
        return NULL;
    }

    return image;
}
void image_free(Image *image)
{   
    //checking if image data is allocated
    if (image == NULL){
        return;
    }

    free(image->data);
    free(image);
}
// Changes the value of a pixel at the given coordinates
void image_set_pixel(Image *image, int x, int y, unsigned char value){

    // Check if the image exists
    if (image == NULL){

        return;
    }

    // Check if coordinates are within image boundaries
    if (x < 0 || x >= image->width || y < 0 || y >= image->height){

        return;
    }

    // Convert 2D coordinates into a 1D array index
    int index = y * image->width + x;

    // Change the pixel value
    image->data[index] = value;
}
// Retrieves the value of a pixel at the given coordinates
unsigned char image_get_pixel(Image *image, int x, int y){

    // Check if the image exists
    if (image == NULL){
        return 0;
    }

    // Check if coordinates are within image boundaries
    if (x < 0 || x >= image->width || y < 0 || y >= image->height){
        return 0;
    }

    // Convert 2D coordinates into a 1D array index
    int index = y * image->width + x;

    // Return the pixel value
    return image->data[index];
}
// Destroys an image and releases its allocated memory
void image_destroy(Image *image){

    // Check if the image exists
    if (image == NULL){
        return;
    }

    // Free the pixel data
    free(image->data);

    // Free the image structure
    free(image);
}