/* Blink caret. */

extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern char CaretEnabled;
extern long CaretState;
extern int CaretImage;
extern char far *AnsiState;

int far PaintCaret() { }

void far BlinkCaret(void)
{
    if (CaretEnabled != 0 && !CaretImage && !(*(int far *)(AnsiState + 16))
        && (TextLeft != 0 || TextTop != 0 || TextRight != 0 || TextBottom !=
        0)) {
        PaintCaret();
        CaretState = 65536L;
    }
}
