/* ASCII status. */

extern char AsciiStatusData[];  /* Referenced by AsciiStatus */
extern char AsciiTxtLine[];  /* Display text for AsciiStatus */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far outtextxy();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ColorText();
extern int far FrameStatus();

/* Local call target for BCC. The object joiner resolves LineNumber in its own module. */
int far LineNumber() { }

/* Handle ASCII status. Uses FrameStatus and LineNumber. */
void far AsciiStatus(long data)
{
    FrameStatus();
    SystemFace();
    JustifyLeft();
    ColorText(1, 40, MaxY - 13, AsciiStatusData);
    outtextxy(120, MaxY - 13, data);
    outtextxy(MaxX - 160, MaxY - 13, AsciiTxtLine);
    LineNumber();
}
