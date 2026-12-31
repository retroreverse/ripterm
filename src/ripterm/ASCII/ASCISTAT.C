/* ASCII status. */

extern char AsciiStatusData[];
extern char AsciiTxtLine[];
extern int MaxY;
extern int MaxX;
extern int far outtextxy();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ColorText();
extern int far FrameStatus();

int far LineNumber() { }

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
