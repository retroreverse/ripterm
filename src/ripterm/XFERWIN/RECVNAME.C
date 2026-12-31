/* Receive name. */

extern long HostBuffer;
extern long FilePos;
extern long FileSize;
extern int XferwinValue5;
extern int Protocol;
extern char far *XferWindow;
extern int far setmem(char far *, int, char);
extern int far stricmp();
extern int far strncpy();

int far ProgressBar() { }
int far ClearField() { }
int far Working() { }

void far ReceiveName(char far *transfer)
{
    FileSize = (*(long far *)(transfer + 16));
    FilePos = (*(long far *)(transfer + 12));
    if (stricmp(HostBuffer, (*(long far *)(transfer + 4))) && (*(char far
        *)(*(char far * far *)(transfer + 4))) != 0 && Protocol >= 5 &&
        XferwinValue5) {
        ClearField((*(int far *)XferWindow) + 23, ((*(int far *)(XferWindow +
            2)) + (*(int far *)(XferWindow + 6))) - 29, ((*(int far
            *)XferWindow) + (*(int far *)(XferWindow + 4))) - 24, ((*(int far
            *)(XferWindow + 2)) + (*(int far *)(XferWindow + 6))) - 18);
    }
    if (stricmp(HostBuffer, (*(long far *)(transfer + 4)))) {
        Working(XferWindow, Protocol, (*(long far *)(transfer + 4)));
    }
    if (Protocol >= 5 && FileSize > 0L) {
        ProgressBar(XferWindow);
    }
    setmem((*(char far * *)&HostBuffer), 128, (char)0);
    strncpy(HostBuffer, (*(long far *)(transfer + 4)), 127);
}
