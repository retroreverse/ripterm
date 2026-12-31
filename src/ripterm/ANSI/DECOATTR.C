/* Decode attr. */

extern char GlyphAttr;
extern char InkBlue;
extern char InkGreen;
extern char InkRed;
extern char InkBright;
extern char PaperBlue;
extern char PaperGreen;
extern char PaperRed;
extern char PaperBright;
extern char far *AnsiState;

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
