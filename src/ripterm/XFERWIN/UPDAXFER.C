/* Update transfer. */

extern long HostBuffer;
extern long TransferCount;
extern long FilePos;
extern long FileSize;
extern long LastTime;
extern int XferwinValue3;
extern int XferMode;
extern int XferwinValue5;
extern char XferwinFmtLd[];
extern char XferwinTxtBlank[];
extern char XferwinFmtD[];
extern char far *XferWindow;
extern int far strcmp();
extern int far strcpy();
extern int far strupr();
extern long far Format();

int far ProgressBar() { }
int far ClearField() { }
int far FieldText() { }
int far FileField() { }
int far ShowRate() { }
long far DosClock() { }
int far StartClock() { }

void far UpdateXfer(char far *transfer)
{
    long offset;
    long offset2;
    char buf[128];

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
