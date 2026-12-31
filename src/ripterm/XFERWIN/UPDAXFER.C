/* Update transfer. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern long TransferCount;  /* Shared by TransferWindow and UpdateXfer */
extern long FilePos;  /* File position shared across routines */
extern long FileSize;  /* File size shared across routines */
extern long LastTime;  /* Last time shared across routines */
extern int XferwinValue3;  /* Shared by TransferWindow and UpdateXfer */
extern int XferMode;  /* Transfer mode shared across routines */
extern int XferwinValue5;  /* Xferwin value 5 shared across routines */
extern char XferwinFmtLd[];  /* Format template for ShowNumber */
extern char XferwinTxtBlank[];  /* Display text for JoinPath */
extern char XferwinFmtD[];  /* Format template for UpdateXfer */
extern char far *XferWindow;  /* Transfer window shared across routines */
extern int far strcmp();
extern int far strcpy();
extern int far strupr();
extern long far Format();

/* Local call target for BCC. The object joiner resolves ProgressBar in its own module. */
int far ProgressBar() { }
/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() { }
/* Local call target for BCC. The object joiner resolves FieldText in its own module. */
int far FieldText() { }
/* Local call target for BCC. The object joiner resolves FileField in its own module. */
int far FileField() { }
/* Local call target for BCC. The object joiner resolves ShowRate in its own module. */
int far ShowRate() { }
/* Local call target for BCC. The object joiner resolves DosClock in its own module. */
long far DosClock() { }
/* Local call target for BCC. The object joiner resolves StartClock in its own module. */
int far StartClock() { }

/* Update transfer. Uses StartClock and ShowRate. */
void far UpdateXfer(char far *transfer)
{
    long offset;  /* Result from DosClock */
    long offset2;  /* Offset 2 */
    char buf[128];  /* Passed to strcpy */

    if (transfer) {
        if ((*(long far *)(transfer + 4))) {
            if (strcmp((*(long far *)(transfer + 4)), HostBuffer)) {
                StartClock();
                if (XferwinValue5) {
                    ClearField((*(int far *)XferWindow) + 23, ((*(int far
                        *)(XferWindow + 2)) + (*(int far *)(XferWindow + 6)))
                        - 29, ((*(int far *)XferWindow) + (*(int far
                        *)(XferWindow + 4))) - 24, ((*(int far *)(XferWindow
                        + 2)) + (*(int far *)(XferWindow + 6))) - 18);
                }
                strcpy(HostBuffer, (*(long far *)(transfer + 4)));
                strcpy(buf, HostBuffer);
                strupr(buf);
                FileField(XferWindow, buf);
            }
        } else {
            if (strcmp((*(long far *)(transfer + 4)), HostBuffer)) {
                if (XferwinValue5) {
                    ClearField((*(int far *)XferWindow) + 23, ((*(int far
                        *)(XferWindow + 2)) + (*(int far *)(XferWindow + 6)))
                        - 29, ((*(int far *)XferWindow) + (*(int far
                        *)(XferWindow + 4))) - 24, ((*(int far *)(XferWindow
                        + 2)) + (*(int far *)(XferWindow + 6))) - 18);
                }
                strcpy(HostBuffer, XferwinTxtBlank);
                FileField(XferWindow, HostBuffer);
            }
        }
        if ((*(long far *)(transfer + 16)) != FileSize) {
            FileSize = (*(long far *)(transfer + 16));
            FieldText((*(int far *)XferWindow) + 158, (*(int far
                *)(XferWindow + 2)) + 51, ((*(int far *)XferWindow) + (*(int
                far *)(XferWindow + 4))) - 20, (*(int far *)(XferWindow + 2))
                + 59, Format(XferwinFmtLd, (*(long far *)(transfer + 16))));
        }
        if ((*(long far *)(transfer + 12)) != FilePos) {
            FilePos = (*(long far *)(transfer + 12));
            FieldText((*(int far *)XferWindow) + 158, (*(int far
                *)(XferWindow + 2)) + 64, ((*(int far *)XferWindow) + (*(int
                far *)(XferWindow + 4))) - 20, (*(int far *)(XferWindow + 2))
                + 72, Format(XferwinFmtLd, (*(long far *)(transfer + 12))));
            if (FileSize > 0L) {
                ProgressBar(XferWindow);
                offset2 = (FileSize - FilePos);
            } else {
                offset2 = 0L;
            }
            if (offset2 > 0L) {
                FieldText((*(int far *)XferWindow) + 158, (*(int far
                    *)(XferWindow + 2)) + 77, ((*(int far *)XferWindow) +
                    (*(int far *)(XferWindow + 4))) - 20, (*(int far
                    *)(XferWindow + 2)) + 85, Format(XferwinFmtLd, offset2));
            }
        }
        if ((*(int far *)(transfer + 60)) != XferwinValue3) {
            XferwinValue3 = (*(int far *)(transfer + 60));
            FieldText((*(int far *)XferWindow) + 158, (*(int far
                *)(XferWindow + 2)) + 129, ((*(int far *)XferWindow) + (*(int
                far *)(XferWindow + 4))) - 20, (*(int far *)(XferWindow + 2))
                + 137, Format(XferwinFmtD, (*(int far *)(transfer + 60))));
        }
        if ((*(long far *)(transfer + 8)) != TransferCount) {
            TransferCount = (*(long far *)(transfer + 8));
            if (!XferMode) {
                FieldText((*(int far *)XferWindow) + 158, (*(int far
                    *)(XferWindow + 2)) + 142, ((*(int far *)XferWindow) +
                    (*(int far *)(XferWindow + 4))) - 20, (*(int far
                    *)(XferWindow + 2)) + 150, Format(XferwinFmtLd, (*(long
                    far *)(transfer + 8))));
            }
        }
        offset = DosClock();
        if (offset > LastTime) {
            LastTime = offset;
            ShowRate();
        }
    }
}
