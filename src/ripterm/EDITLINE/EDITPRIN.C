/* Edit print. */

extern int far moveto();
extern int far vsprintf();
extern int far PaintEdit();

/* Edit print. Calls PaintEdit. */
void far EditPrint(int x, int y, long text, long fmt, int ink, int paper)
{
    char far *argptr;  /* Argptr */
    char buf[80];  /* Passed to vsprintf */

    argptr = (char far *)&ink;
    vsprintf(buf, fmt, argptr);
    moveto(x, y);
    PaintEdit(x, y, text, buf);
}
