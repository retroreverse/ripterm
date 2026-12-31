/* Show caret. */

extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern char CaretEnabled;
extern int CaretState;
extern int CaretImage;
extern char far *AnsiState;

int far PaintCaret() { }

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
