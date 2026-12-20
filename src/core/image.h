
#ifndef IMAGE_H
#define IMAGE_H
// creating the struct for the image
typedef struct{

    int width;
    int height;
    int channels;
    unsigned char *data;

} Image;

Image *image_create(int width, int height);
void image_free(Image *image);

// Changes the value of a pixel
void image_set_pixel(Image *image, int x, int y, unsigned char value);

// Retrieves the value of a pixel
unsigned char image_get_pixel(Image *image, int x, int y);

// Releases image memory
void image_destroy(Image *image);

#endif
