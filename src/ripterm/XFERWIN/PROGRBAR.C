/* Redraw the transfer indicator when the percentage changes. */

typedef struct {
    int x, y, width, height;
} Window;

extern int FilePos, FilePosHi, FileSize, FileSizeHi;
extern int XferwinValue4, XferFrame;
extern float ProgressBarTable;
extern int far Percent();
extern void far setfillstyle();
extern void far line();
extern void far bar();

void far ShadeBox() {}

void far ProgressBar(Window far *window)
{
    int left, right;
    long width;
    double fraction;
    int percent;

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
