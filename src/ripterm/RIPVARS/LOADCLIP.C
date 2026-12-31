/* Restore the saved clipboard picture and its dimensions. */

extern int ComPort, ComPortSeg;
extern int ClipImage, ClipSegment, ClipWidth, ClipHeight, ClipReady;
extern char VarTxtRipclipBrd[], VarTxtErrorRestoringClip[];
extern char PhoneioFmtToryEntrS[];
extern int far open();
extern int far close();
extern unsigned far read();
extern long far filelength();
extern int far Message();

typedef struct {
    char driver[106];
    void(far *pause)();
} Port;

#define PORT (*(Port far **)&ComPort)

void far ClearClipboard() {}

void far LoadClipboard(void)
{
    int handle;
    long size;

    PORT->pause(ComPort, ComPortSeg, 1);
    if ((handle = open(VarTxtRipclipBrd, (unsigned)PhoneioFmtToryEntrS)) ==
        -1) {
    clear:
        ClearClipboard();
    } else {
        if ((size = filelength(handle)) <= 0) {
        failed:
            close(handle);
            goto clear;
        }
        if (read(handle, &ClipWidth, 2) != 2 ||
            read(handle, &ClipHeight, 2) != 2 ||
            read(handle, ClipImage, ClipSegment, (unsigned)size - 4) !=
                size - 4L) {
            Message(-1, VarTxtErrorRestoringClip);
            goto failed;
        }
        close(handle);
        ClipReady = size - 4;
    }
    PORT->pause(ComPort, ComPortSeg, 0);
}
