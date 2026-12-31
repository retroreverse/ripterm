/* Move caret. */

extern int EditWidth;  /* Edit width shared across routines */
extern int far EditCaret();
extern int far ShowEdit();

/* Move caret. Calls EditCaret and ShowEdit. */
void far MoveCaret(int x, int y, int position, long text, int width, int
    flags, long color)
{
    EditCaret(x + (position * EditWidth), y);
    ShowEdit(x, y, text, (!width ? flags + 1 : flags), color);
}
