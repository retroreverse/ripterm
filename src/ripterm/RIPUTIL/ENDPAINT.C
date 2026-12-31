/* End paint. */

extern int far PollMouse();
extern int far ShowCaret();

void far EndPaint(void)
{
    ShowCaret();
    PollMouse();
}
