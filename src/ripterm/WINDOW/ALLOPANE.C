/* Allocate all four screen images or release the partial set. */

typedef struct {
    int left, top, width, height;
    char frame[8];
    void *image[4];
    struct {
        int top, bottom;
    } strip[4];
    unsigned size[4];
    char title[6];
    char name[1];
} Window;

#include <alloc.h>

int AllocPanes(Window *win)
{
    void *image[4];
    int failed = 0;
    int i;

    image[0] = image[1] = image[2] = image[3] = 0;
    for (i = 0; i < 4; i++) {
        if (!(image[i] = malloc(win->size[i]))) {
            failed = 1;
            break;
        }
    }
    if (failed) {
        for (i = 0; i < 4; i++) {
            if (image[i]) {
                farfree(image[i]);
                image[i] = 0;
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++)
        win->image[i] = image[i];
    return 1;
}
