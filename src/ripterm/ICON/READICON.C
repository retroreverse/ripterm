/* Load a BGI icon from disk and display it on screen. */

#include <io.h>
#include <mem.h>
#include <string.h>

typedef struct {
    char pad[106];
    void (far *pause)();
} ComDevice;

extern ComDevice far *ComPort;
extern void far *ClipImage;
extern int GraphLeft, GraphTop;
extern unsigned ClipReady;
extern int ClipWidth, ClipHeight;
extern char ReadIconFlag[];
extern char IconTxtIcn[], IconTxtIcon[];
extern char IconTxtInvalidIconFormat[], IconTxtErrorReadingFile[];
extern int far *WorkBuf;
extern int far IconError();
extern unsigned far IconStride();
extern void far Thump();
extern int far CheckPath();
extern char far *far FindIcon();
extern void far DefaultExt();
extern void far putimage();

void far MissingIcon() {}

int far ReadIcon(int x, int y, int mode, int clip, char far *name)
{
    unsigned stride;
    int rows, height;
    int hdr[2];
    char path[80];
    int fd;
    unsigned size;

    ComPort->pause(ComPort, 1);
    DefaultExt(strcpy(path, name), ReadIconFlag, IconTxtIcn);
    name = FindIcon(path);
    if (CheckPath(name)) {
        Thump();
        ComPort->pause(ComPort, 0);
        return 0;
    }
    strupr(name);
    if ((fd = open(name, 0x8001, 0x100)) == -1) {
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
        if (size <= 0x7fffU) {
            if (read(fd, WorkBuf, size) != size)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            putimage(x, y, WorkBuf, mode);
        } else {
            if (read(fd, hdr, 4) != 4)
                return IconError(fd, 313, IconTxtErrorReadingFile);
            height = hdr[1] + 1;
            stride = 0;
            rows = 0;
            while (stride < 0x7fffU)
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
