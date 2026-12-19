#ifndef PROCESSING_H
#define PROCESSING_H

#include "image.h"

// Inverts the brightness of an image
void image_invert(Image *image);

// Adjusts image brightness
void image_brightness(Image *image, int adjustment);

// Converts an image into black and white
void image_threshold(Image *image, unsigned char threshold);

#endif