/* Begin paint. */

extern int far SuspendMouse();
extern int far HideCaret();

/* Begin paint. Calls SuspendMouse and HideCaret. */
void far BeginPaint(void)
{
    SuspendMouse();
    HideCaret();
}
