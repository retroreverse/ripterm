/* Reset ANSI. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TabStops[];  /* Tab stops shared across routines */
extern char far *AnsiState;  /* ANSI state shared across routines */
extern char AnsiDefaults[];  /* Referenced by ResetAnsi */
extern int far setmem(char far *, int, char);

/* Local call target for BCC. The object joiner resolves DecodeAttr in its own module. */
int far DecodeAttr() { }

/* Reset ANSI. Calls DecodeAttr. */
void far ResetAnsi(void)
{
    int i;

    AnsiState = AnsiDefaults;
    setmem(AnsiState, 18, (char)0);
    (*(int far *)(AnsiState + 4)) = 15;
    (*(int far *)(AnsiState + 6)) = 0;
    (*(int far *)(AnsiState + 10)) = 0;
    (*(long far *)(AnsiState + 12)) = 0L;
    (*(int far *)(AnsiState + 8)) = 0;
    (*(int far *)AnsiState) = 0;
    (*(int far *)(AnsiState + 2)) = 0;
    CursorCol = 0;
    CursorRow = 0;
    setmem(TabStops, 100, (char)0);
    i = 0;
    do {
        TabStops[i] = 1;
        i += 8;  /* standard tab interval */
    } while (i < 100);
    DecodeAttr();
}
