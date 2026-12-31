/* Show edit. */

extern char EditlineFmtS2[];
extern int far setmem(char far *, int, char);
extern int far PaintEdit();

int far EditPrint() { }

void far ShowEdit(int x, int y, long position, int text, long width)
{
    char buf[80];

    setmem(buf, 80, (char)32);
    (*(char *)&buf[text]) = 0;
    PaintEdit(x, y, position, buf);
    EditPrint(x, y, position, EditlineFmtS2, width);
}
