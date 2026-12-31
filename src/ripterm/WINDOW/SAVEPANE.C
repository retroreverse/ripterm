/* Save the screen behind a window. */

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

extern void GetImage(int, int, int, int, void *);
/* Local call target for BCC. The object joiner resolves WritePanes in its own module. */
int WritePanes(Window *win) { }

/* Save the screen behind a window. Calls WritePanes and GetImage. */
void SavePanes(Window *win)
{
    int left, right;  /* Passed to GetImage, Right */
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
