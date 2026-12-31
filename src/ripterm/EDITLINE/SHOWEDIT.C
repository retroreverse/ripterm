/* Show edit. */

extern char EditlineFmtS2[];  /* Format template for EditChar */
extern int far setmem(char far *, int, char);
extern int far PaintEdit();

/* Local call target for BCC. The object joiner resolves EditPrint in its own module. */
int far EditPrint() { }

/* Show edit. Calls PaintEdit and EditPrint. */
void far ShowEdit(int x, int y, long position, int text, long width)
{
    char buf[80];  /* Passed to setmem */

    setmem(buf, 80, (char)32);
    (*(char *)&buf[text]) = 0;
    PaintEdit(x, y, position, buf);
    EditPrint(x, y, position, EditlineFmtS2, width);
}
