/* Switch the status line on or off. */

extern int far *Setup;  /* Setup shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */

/* Local call target for BCC. The object joiner resolves DrawStatus in its own module. */
void far DrawStatus() { }

/* Switch the status line on or off. Calls DrawStatus. */
void far ToggleStatus(void)
{
    StatusVisible = !StatusVisible;
    Setup[4] = StatusVisible;
    DrawStatus();
}
