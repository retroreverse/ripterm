/* Show status. */

extern int StatusVisible;  /* Status visible shared across routines */

/* Local call target for BCC. The object joiner resolves ToggleStatus in its own module. */
int far ToggleStatus() { }

/* Show status. Calls ToggleStatus. */
void far ShowStatus(void)
{
    if (!StatusVisible) {
        ToggleStatus();
    }
}
