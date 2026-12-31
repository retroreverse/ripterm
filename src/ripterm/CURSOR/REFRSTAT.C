/* Refresh status. */

extern int StatusVisible;  /* Status visible shared across routines */
extern int far DrawStatus();

/* Refresh status. Calls DrawStatus. */
void far RefreshStatus(void)
{
    if (StatusVisible) {
        DrawStatus();
    }
}
