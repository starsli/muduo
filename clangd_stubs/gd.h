#ifndef CLANGD_STUB_GD_H
#define CLANGD_STUB_GD_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct gdImageStruct* gdImagePtr;
typedef struct gdFont
{
  int w;
  int h;
} gdFont;

gdImagePtr gdImageCreate(int width, int height);
void gdImageDestroy(gdImagePtr image);
int gdImageColorAllocate(gdImagePtr image, int red, int green, int blue);
void gdImageFilledRectangle(gdImagePtr image, int x1, int y1, int x2, int y2,
                            int color);
void gdImageSetThickness(gdImagePtr image, int thickness);
void gdImageLine(gdImagePtr image, int x1, int y1, int x2, int y2, int color);
void gdImageString(gdImagePtr image, gdFont* font, int x, int y,
                   unsigned char* text, int color);
void* gdImagePngPtr(gdImagePtr image, int* size);
void gdFree(void* ptr);

#ifdef __cplusplus
}
#endif

#endif
