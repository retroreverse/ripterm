/* Show caret. */

extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern char CaretEnabled;  /* Caret enabled shared across routines */
extern int CaretState;  /* Caret state shared across routines */
extern int CaretImage;  /* Caret image shared across routines */
extern char far *AnsiState;  /* ANSI state shared across routines */

/* Local call target for BCC. The object joiner resolves PaintCaret in its own module. */
int far PaintCaret() { }

/* Show caret. Calls PaintCaret. */
void far ShowCaret(void)
{
    if (CaretEnabled != 0 && !CaretImage && !(*(int far *)(AnsiState + 16))
        && (TextLeft != 0 || TextTop != 0 || TextRight != 0 || TextBottom !=
        0)) {
        if (!CaretState) {
            PaintCaret();
            CaretImage = 1;
        }
        if ((++CaretState) == 3000) {
            CaretState = 0;
        }
    }
}
