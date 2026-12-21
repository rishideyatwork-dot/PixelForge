
#ifndef IMAGE_H
#define IMAGE_H
typedef struct{

    int width;
    int height;
    int channels;
    unsigned char *data;

} Image;

Image *image_create(int width, int height);
void image_free(Image *image);

void image_set_pixel(Image *image, int x, int y, unsigned char value);

unsigned char image_get_pixel(Image *image, int x, int y);

void image_destroy(Image *image);

#endif
