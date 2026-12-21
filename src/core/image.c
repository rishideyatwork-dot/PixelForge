#include <stdlib.h>
#include <stdint.h>
#include "image.h"

Image *image_create(int width, int height){
    if (width <= 0 || height <= 0 || (size_t)width > SIZE_MAX / (size_t)height){
        return NULL;
    }
    Image *image = malloc(sizeof(Image));
    if (image == NULL){
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->channels = 1;
    image->data = calloc((size_t)width * (size_t)height, sizeof(unsigned char));
    if (image->data == NULL){
        free(image);
        return NULL;
    }

    return image;
}
void image_free(Image *image)
{   
    if (image == NULL){
        return;
    }

    free(image->data);
    free(image);
}
void image_set_pixel(Image *image, int x, int y, unsigned char value){

    if (image == NULL || image->data == NULL){

        return;
    }

    if (x < 0 || x >= image->width || y < 0 || y >= image->height){

        return;
    }

    size_t index = (size_t)y * (size_t)image->width + (size_t)x;

    image->data[index] = value;
}
unsigned char image_get_pixel(Image *image, int x, int y){

    if (image == NULL || image->data == NULL){
        return 0;
    }

    if (x < 0 || x >= image->width || y < 0 || y >= image->height){
        return 0;
    }

    size_t index = (size_t)y * (size_t)image->width + (size_t)x;

    return image->data[index];
}
void image_destroy(Image *image){

    if (image == NULL){
        return;
    }

    free(image->data);

    free(image);
}
