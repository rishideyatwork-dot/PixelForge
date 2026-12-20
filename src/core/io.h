#ifndef IO_H
#define IO_H

#include "image.h"

// Loads a PGM image from a file
Image *image_load(const char *filename);

// Saves an image to a PGM file
int image_save(const char *filename, Image *image);

// Displays an image using the default Windows image viewer
int image_view(const Image *image);

#endif