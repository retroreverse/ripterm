/* Transfer message. */

extern long MessageBuf;
extern char XferwinFmt3939S[];
extern char far *XferWindow;
extern int far vsprintf();
extern long far Format();

int far FieldText() { }

void far XferMessage(long fmt, int first, int second)
{
    char far *argptr;

    argptr = (char far *)&first;
    vsprintf(MessageBuf, fmt, argptr);
    FieldText((*(int far *)XferWindow) + 23, (*(int far *)(XferWindow + 2)) +
        160, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 168, Format(XferwinFmt3939S,
        MessageBuf));
}
