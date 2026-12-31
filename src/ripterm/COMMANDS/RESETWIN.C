/* Reset window. */

extern int far TextWindow();
extern int far BlinkCaret();

/* Reset window. Calls TextWindow and BlinkCaret. */
void far ResetWindow(void)
{
    TextWindow(0, 1);
    BlinkCaret();
}
