/* Send name. */

extern long HostBuffer;
extern long FilePos;
extern long FileSize;
extern int XferwinValue5;
extern int Protocol;
extern char far *XferWindow;
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far stricmp();
extern int far strncpy();
extern int far StripDir();

int far ProgressBar() { }
int far ClearField() { }
int far Working() { }

void far SendName(char far *transfer)
{
    char buf[256];

    FileSize = (*(long far *)(transfer + 16));
    FilePos = (*(long far *)(transfer + 12));
    if (XferwinValue5) {
        ClearField((*(int far *)XferWindow) + 23, ((*(int far *)(XferWindow +
            2)) + (*(int far *)(XferWindow + 6))) - 29, ((*(int far
            *)XferWindow) + (*(int far *)(XferWindow + 4))) - 24, ((*(int far
            *)(XferWindow + 2)) + (*(int far *)(XferWindow + 6))) - 18);
    }
    if (stricmp(HostBuffer, (*(long far *)(transfer + 4)))) {
        if (XferwinValue5) {
            ClearField((*(int far *)XferWindow) + 23, ((*(int far
                *)(XferWindow + 2)) + (*(int far *)(XferWindow + 6))) - 29,
                ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) -
                24, ((*(int far *)(XferWindow + 2)) + (*(int far
                *)(XferWindow + 6))) - 18);
        }
        strcpy(buf, (*(long far *)(transfer + 4)));
        StripDir(buf);
        Working(XferWindow, Protocol, buf);
    }
    if (FileSize > 0L) {
        ProgressBar(XferWindow);
    }
    setmem((*(char far * *)&HostBuffer), 128, (char)0);
    strncpy(HostBuffer, (*(long far *)(transfer + 4)), 127);
}
