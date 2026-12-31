/* Save the strips of a window in a temporary file. */

#include <fcntl.h>
#include <io.h>
#include <dos.h>
#include <stat.h>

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

extern unsigned WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern char WindowTxtErrorClipPaneBuffe[], WindowFmtErrorWritingTempFi[];  /* Used together in WritePanes */
extern void Message(int, char *, ...);
extern void HideMouse(void);
extern void GetImage(int, int, int, int, unsigned, unsigned);

/* Save the strips of a window in a temporary file. Uses Message and HideMouse. */
int WritePanes(Window *win)
{
    int left, right, i, file;  /* Passed to GetImage, Right, Result from open */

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
