/* Receive name. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern long FilePos;  /* File position shared across routines */
extern long FileSize;  /* File size shared across routines */
extern int XferwinValue5;  /* Xferwin value 5 shared across routines */
extern int Protocol;  /* Shared by ReceiveName and SendName */
extern char far *XferWindow;  /* Transfer window shared across routines */
extern int far setmem(char far *, int, char);
extern int far stricmp();
extern int far strncpy();

/* Local call target for BCC. The object joiner resolves ProgressBar in its own module. */
int far ProgressBar() { }
/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() { }
/* Local call target for BCC. The object joiner resolves Working in its own module. */
int far Working() { }

/* Receive name. Uses ClearField and ProgressBar. */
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
