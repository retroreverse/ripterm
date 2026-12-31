/* Show entry. */

extern char EditlineFmtS2[];  /* Format template for EditChar */
extern int far setmem(char far *, int, char);
extern int far PaintEntry();

/* Local call target for BCC. The object joiner resolves EditPrintf in its own module. */
int far EditPrintf() { }

/* Show entry. Calls PaintEntry and EditPrintf. */
void far ShowEntry(int x, int y, long position, int text, long width)
{
    char buf[80];  /* Passed to setmem */

    setmem(buf, 80, (char)32);
    (*(char *)&buf[text]) = 0;
    PaintEntry(x, y, position, buf);
    EditPrintf(x, y, position, EditlineFmtS2, width);
}
