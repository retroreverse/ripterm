/* Transfer message. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern char XferwinFmt3939S[];  /* Format template for XferMessage */
extern char far *XferWindow;  /* Transfer window shared across routines */
extern int far vsprintf();
extern long far Format();

/* Local call target for BCC. The object joiner resolves FieldText in its own module. */
int far FieldText() { }

/* Handle transfer message. Calls FieldText and Format. */
void far XferMessage(long fmt, int first, int second)
{
    char far *argptr;  /* Argptr */

    argptr = (char far *)&first;
    vsprintf(MessageBuf, fmt, argptr);
    FieldText((*(int far *)XferWindow) + 23, (*(int far *)(XferWindow + 2)) +
        160, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 168, Format(XferwinFmt3939S,
        MessageBuf));
}
