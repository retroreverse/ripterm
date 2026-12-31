/* Begin paint. */

extern int far SuspendMouse();
extern int far HideCaret();

void far BeginPaint(void)
{
    SuspendMouse();
    HideCaret();
}
