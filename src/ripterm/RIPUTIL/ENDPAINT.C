/* End paint. */

extern int far PollMouse();
extern int far ShowCaret();

/* End paint. Calls ShowCaret and PollMouse. */
void far EndPaint(void)
{
    ShowCaret();
    PollMouse();
}
