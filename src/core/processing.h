#ifndef PROCESSING_H
#define PROCESSING_H

#include "image.h"

void image_invert(Image *image);

void image_brightness(Image *image, int adjustment);

void image_threshold(Image *image, unsigned char threshold);

void image_contrast(Image *image, float factor);

void image_flip_horizontal(Image *image);

void image_flip_vertical(Image *image);

#endif