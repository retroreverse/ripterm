/* Show entry. */

extern char EditlineFmtS2[];
extern int far setmem(char far *, int, char);
extern int far PaintEntry();

int far EditPrintf() { }

void far ShowEntry(int x, int y, long position, int text, long width)
{
    char buf[80];

    setmem(buf, 80, (char)32);
    (*(char *)&buf[text]) = 0;
    PaintEntry(x, y, position, buf);
    EditPrintf(x, y, position, EditlineFmtS2, width);
}
