/* Allocate all four screen images or release the partial set. */

typedef struct {
    int left, top, width, height;  /* Left, Top, Horizontal extent, Vertical extent */
    char frame[8];  /* Frame */
    void *image[4];  /* Image */
    struct {
        int top, bottom;  /* Top, Bottom */
    } strip[4];
    unsigned size[4];  /* Storage size */
    char title[6];  /* Title */
    char name[1];  /* Name string */
} Window;

#include <alloc.h>

/* Allocate all four screen images or release the partial set. Called by InitPanes. */
int AllocPanes(Window *win)
{
    void *image[4];  /* Image */
    int failed = 0;  /* Failed */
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
