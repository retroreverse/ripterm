/* Switch the status line on or off. */

extern int far *Setup;
extern int StatusVisible;

void far DrawStatus() { }

void far ToggleStatus(void)
{
    StatusVisible = !StatusVisible;
    Setup[4] = StatusVisible;
    DrawStatus();
}
