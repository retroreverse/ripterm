/* Redraw the transfer indicator when the percentage changes. */

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

extern int FilePos, FilePosHi, FileSize, FileSizeHi;  /* Used together in ProgressBar */
extern int XferwinValue4, XferFrame;  /* Used together in ProgressBar */
extern float ProgressBarTable;  /* Referenced by ProgressBar */
extern int far Percent();
extern void far setfillstyle();
extern void far line();
extern void far bar();

/* Local call target for BCC. The object joiner resolves ShadeBox in its own module. */
void far ShadeBox() {}

/* Redraw the transfer indicator when the percentage changes. */
void far ProgressBar(Window far *window)
{
    int left, right;  /* Passed to line, Right */
    long width;  /* Horizontal extent */
    double fraction;  /* Fraction */
    int percent;  /* Result from Percent */

    if (!(FileSize | FileSizeHi) || !XferFrame)
        return;
    percent = Percent(FilePos, FilePosHi, FileSize, FileSizeHi);
    if (percent == XferwinValue4)
        return;
    XferwinValue4 = percent;
    left = window->x + 23;
    right = window->x + window->width - 24;
    width = right - left + 1;
    fraction = percent / ProgressBarTable;
    width = (int)(width * fraction);
    setfillstyle(1, 9);
    if (width <= 0)
        line(left, window->y + window->height - 29, left,
             window->y + window->height - 18);
    else {
        bar(left, window->y + window->height - 29, left + (int)width - 1,
            window->y + window->height - 18);
        ShadeBox(left, window->y + window->height - 29, left + (int)width - 1,
                 window->y + window->height - 18, 1, 11, 7);
    }
}
