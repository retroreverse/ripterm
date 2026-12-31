/* Save the screen behind a window. */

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

extern void GetImage(int, int, int, int, void *);
int WritePanes(Window *win) { }

void SavePanes(Window *win)
{
    int left, right;
    register int i;

    if (*win->name)
        WritePanes(win);
    else if (win->size[0]) {
        left = win->left;
        right = win->left + win->width - 1;
        for (i = 0; i < 4; i++)
            GetImage(left, win->strip[i].top, right, win->strip[i].bottom,
                     win->image[i]);
    }
}
