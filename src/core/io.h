#ifndef IO_H
#define IO_H

#include "image.h"

Image *image_load(const char *filename);

int image_save(const char *filename, Image *image);

int image_view(const Image *image);

#endif