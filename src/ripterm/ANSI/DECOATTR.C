/* Decode attr. */

extern char GlyphAttr;  /* Referenced by DecodeAttr */
extern char InkBlue;  /* Referenced by DecodeAttr */
extern char InkGreen;  /* Referenced by DecodeAttr */
extern char InkRed;  /* Referenced by DecodeAttr */
extern char InkBright;  /* Referenced by DecodeAttr */
extern char PaperBlue;  /* Referenced by DecodeAttr */
extern char PaperGreen;  /* Referenced by DecodeAttr */
extern char PaperRed;  /* Referenced by DecodeAttr */
extern char PaperBright;  /* Referenced by DecodeAttr */
extern char far *AnsiState;  /* ANSI state shared across routines */

/* Decode attribute. Called by DoEscape and ResetAnsi. */
void far DecodeAttr(void)
{
    PaperBright = (*(char far *)(AnsiState + 6)) & 8;
    PaperRed = (*(char far *)(AnsiState + 6)) & 4;
    PaperGreen = (*(char far *)(AnsiState + 6)) & 2;
    PaperBlue = (*(char far *)(AnsiState + 6)) & 1;
    InkBright = (*(char far *)(AnsiState + 4)) & 8;
    InkRed = (*(char far *)(AnsiState + 4)) & 4;
    InkGreen = (*(char far *)(AnsiState + 4)) & 2;
    InkBlue = (*(char far *)(AnsiState + 4)) & 1;
    GlyphAttr = (*(char far *)(AnsiState + 12));
}
