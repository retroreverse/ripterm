/* Hide status. */

extern int StatusVisible;  /* Status visible shared across routines */

/* Local call target for BCC. The object joiner resolves ToggleStatus in its own module. */
int far ToggleStatus() { }

/* Hide status. Calls ToggleStatus. */
void far HideStatus(void)
{
    if (StatusVisible) {
        ToggleStatus();
    }
}
