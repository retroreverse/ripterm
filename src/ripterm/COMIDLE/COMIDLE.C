/* Com idle. */

extern int far YieldWindows();
extern int far YieldDesqView();

int far ComIdle(void)
{
    YieldWindows();
    YieldDesqView();
    return 0;
}
