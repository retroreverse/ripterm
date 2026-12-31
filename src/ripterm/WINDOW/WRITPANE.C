/* Save the strips of a window in a temporary file. */

#include <fcntl.h>
#include <io.h>
#include <dos.h>
#include <stat.h>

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

extern unsigned WorkBuf, WorkSeg;
extern char WindowTxtErrorClipPaneBuffe[], WindowFmtErrorWritingTempFi[];
extern void Message(int, char *, ...);
extern void HideMouse(void);
extern void GetImage(int, int, int, int, unsigned, unsigned);

int WritePanes(Window *win)
{
    int left, right, i, file;

    left = win->left;
    right = win->left + win->width - 1;
    if (!(void *)MK_FP(WorkSeg, WorkBuf)) {
        Message(-1, WindowTxtErrorClipPaneBuffe);
        return 0;
    }
    if ((file = open(win->name, O_WRONLY | O_BINARY | O_CREAT | O_TRUNC,
                     S_IREAD | S_IWRITE)) == -1) {
        *win->name = 0;
        return 0;
    }
    for (i = 0; i < 4; i++) {
        GetImage(left, win->strip[i].top, right, win->strip[i].bottom,
                 WorkBuf, WorkSeg);
        if (write(file, MK_FP(WorkSeg, WorkBuf), win->size[i])
            != win->size[i]) {
            Message(-1, WindowFmtErrorWritingTempFi, i);
            HideMouse();
            close(file);
            *win->name = 0;
            unlink(win->name);
            return 0;
        }
    }
    close(file);
    return 1;
}
