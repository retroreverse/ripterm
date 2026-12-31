/* Bright ink. */

extern char far *AnsiState;

void far BrightInk(void)
{
    if (((*(int far *)(AnsiState + 4)) < 8 && (*(int far *)(AnsiState + 10)))
        || ((*(int far *)(AnsiState + 4)) < 8 && (*(int far *)(AnsiState +
        8)))) {
        (*(int far *)(AnsiState + 4)) += 8;
    }
}
