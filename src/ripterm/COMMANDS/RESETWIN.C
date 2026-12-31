/* Reset window. */

extern int far TextWindow();
extern int far BlinkCaret();

void far ResetWindow(void)
{
    TextWindow(0, 1);
    BlinkCaret();
}
