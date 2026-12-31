/* Edit printf. */

extern int far moveto();
extern int far vsprintf();
extern int far PaintEntry();

void far EditPrintf(int x, int y, long text, long fmt, int ink, int paper)
{
    char far *argptr;
    char buf[80];

    argptr = (char far *)&ink;
    vsprintf(buf, fmt, argptr);
    moveto(x, y);
    PaintEntry(x, y, text, buf);
}
