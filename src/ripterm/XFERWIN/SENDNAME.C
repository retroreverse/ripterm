/* Send name. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern long FilePos;  /* File position shared across routines */
extern long FileSize;  /* File size shared across routines */
extern int XferwinValue5;  /* Xferwin value 5 shared across routines */
extern int Protocol;  /* Shared by ReceiveName and SendName */
extern char far *XferWindow;  /* Transfer window shared across routines */
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far stricmp();
extern int far strncpy();
extern int far StripDir();

/* Local call target for BCC. The object joiner resolves ProgressBar in its own module. */
int far ProgressBar() { }
/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() { }
/* Local call target for BCC. The object joiner resolves Working in its own module. */
int far Working() { }

/* Send name. Uses ClearField and ProgressBar. */
void far SendName(char far *transfer)
{
    char buf[256];  /* Passed to strcpy */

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
