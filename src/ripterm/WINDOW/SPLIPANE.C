/* Divide a window into four horizontal strips. */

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

void SplitPanes(Window *win)
{
    int rows = win->height / 4;

    win->image[0] = win->image[1] = win->image[2] = win->image[3] = 0;
    win->strip[0].top = win->top;
    win->strip[0].bottom = win->strip[0].top + rows - 1;
    win->strip[1].top = win->strip[0].bottom + 1;
    win->strip[1].bottom = win->strip[1].top + rows - 1;
    win->strip[2].top = win->strip[1].bottom + 1;
    win->strip[2].bottom = win->strip[2].top + rows - 1;
    win->strip[3].top = win->strip[2].bottom + 1;
    win->strip[3].bottom = win->top + win->height - 1;
}
