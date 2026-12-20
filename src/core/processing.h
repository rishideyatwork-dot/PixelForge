#ifndef PROCESSING_H
#define PROCESSING_H

#include "image.h"

// Inverts the brightness of an image
void image_invert(Image *image);

// Adjusts image brightness
void image_brightness(Image *image, int adjustment);

// Converts an image into black and white
void image_threshold(Image *image, unsigned char threshold);

// Adjust image contrast
void image_contrast(Image *image, float factor);

// Flip image horizontally
void image_flip_horizontal(Image *image);

// Flip image vertically
void image_flip_vertical(Image *image);

#endif