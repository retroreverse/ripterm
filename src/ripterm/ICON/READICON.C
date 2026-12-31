/* Load a BGI icon from disk and display it on screen. */

#include <io.h>
#include <mem.h>
#include <string.h>

typedef struct {
    char pad[106];  /* Layout padding */
    void (far *pause)();  /* Pause callback */
} ComDevice;

extern ComDevice far *ComPort;  /* Com port shared across routines */
extern void far *ClipImage;  /* Clip image shared across routines */
extern int GraphLeft, GraphTop;  /* Used together in ClearTerminal */
extern unsigned ClipReady;  /* Clip ready shared across routines */
extern int ClipWidth, ClipHeight;  /* Used together in ClearClipboard */
extern char ReadIconFlag[];  /* Referenced by ReadIcon */
extern char IconTxtIcn[], IconTxtIcon[];  /* Used together in ReadIcon */
extern char IconTxtInvalidIconFormat[], IconTxtErrorReadingFile[];  /* Used together in ReadIcon */
extern int far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int far IconError();
extern unsigned far IconStride();
extern void far Thump();
extern int far CheckPath();
extern char far *far FindIcon();
extern void far DefaultExt();
extern void far putimage();

/* Local call target for BCC. The object joiner resolves MissingIcon in its own module. */
void far MissingIcon() {}

/* Load a BGI icon from disk and display it on screen. Uses DefaultExt and IconStride. */
int far ReadIcon(int x, int y, int mode, int clip, char far *name)
{
    unsigned stride;  /* Result from IconStride */
    int rows, height;  /* Rows, Vertical extent */
    int hdr[2];  /* Passed to movmem */
    char path[80];  /* Passed to strcpy */
    int fd;  /* Result from open */
    unsigned size;  /* Result from filelength */

    ComPort->pause(ComPort, 1);
    DefaultExt(strcpy(path, name), ReadIconFlag, IconTxtIcn);
    name = FindIcon(path);
    if (CheckPath(name)) {
        Thump();
        ComPort->pause(ComPort, 0);
        return 0;
    }
    strupr(name);
    if ((fd = open(name, 0x8001, 256)) == -1) {
        MissingIcon(x, y, IconTxtIcon, path);
        ComPort->pause(ComPort, 0);
        return 0;
    }
    if ((size = (unsigned)filelength(fd)) < 5 || size > 0xfffcU)
        return IconError(fd, 309, IconTxtInvalidIconFormat);
    if (clip) {
        if (read(fd, ClipImage, size) != size)
            return IconError(fd, 313, IconTxtErrorReadingFile);
        putimage(ClipWidth = x, ClipHeight = y, ClipImage, mode);
        ClipWidth += GraphLeft;
        ClipHeight += GraphTop;
        ClipReady = size;
    } else {
        if (size <= 32767U) {
            if (read(fd, WorkBuf, size) != size)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            putimage(x, y, WorkBuf, mode);
        } else {
            if (read(fd, hdr, 4) != 4)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            height = hdr[1] + 1;
            stride = 0;
            rows = 0;
            while (stride < 32767U)
                stride = IconStride(++rows, hdr);
            stride = IconStride(--rows, hdr);
            movmem(hdr, WorkBuf, 4);
            if (read(fd, (char far *)WorkBuf + 4, stride - 6) != stride - 6)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            WorkBuf[1] = rows - 1;
            putimage(x, y, WorkBuf, mode);
            y += rows;
            if (read(fd, (char far *)WorkBuf + 4, size - stride + 2) !=
                size - stride + 2)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            WorkBuf[1] = height - rows - 1;
            putimage(x, y, WorkBuf, mode);
        }
    }
    close(fd);
    ComPort->pause(ComPort, 0);
    return 1;
}
