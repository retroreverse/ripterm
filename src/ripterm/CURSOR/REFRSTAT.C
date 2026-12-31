/* Refresh status. */

extern int StatusVisible;
extern int far DrawStatus();

void far RefreshStatus(void)
{
    if (StatusVisible) {
        DrawStatus();
    }
}
