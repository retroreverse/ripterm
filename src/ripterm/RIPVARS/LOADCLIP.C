/* Restore the saved clipboard picture and its dimensions. */

extern int ComPort, ComPortSeg;  /* Used together in HostChoice */
extern int ClipImage, ClipSegment, ClipWidth, ClipHeight, ClipReady;  /* Used together in ExpandVar */
extern char VarTxtRipclipBrd[], VarTxtErrorRestoringClip[];  /* Used together in LoadClipboard */
extern char PhoneioFmtToryEntrS[];  /* Format template for LoadClipboard */
extern int far open();
extern int far close();
extern unsigned far read();
extern long far filelength();
extern int far Message();

typedef struct {
    char driver[106];  /* Driver */
    void(far *pause)();  /* Pause callback */
} Port;

#define PORT (*(Port far **)&ComPort)

/* Local call target for BCC. The object joiner resolves ClearClipboard in its own module. */
void far ClearClipboard() {}

/* Restore the saved clipboard picture and its dimensions. Calls ClearClipboard and
   Message. */
void far LoadClipboard(void)
{
    int handle;  /* Result from open */
    long size;  /* Result from filelength */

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
