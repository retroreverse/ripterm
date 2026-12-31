/* Com idle. */

extern int far YieldWindows();
extern int far YieldDesqView();

/* Determine the com idle. Calls YieldWindows and YieldDesqView. */
int far ComIdle(void)
{
    YieldWindows();
    YieldDesqView();
    return 0;
}
