/* Hide status. */

extern int StatusVisible;

int far ToggleStatus() { }

void far HideStatus(void)
{
    if (StatusVisible) {
        ToggleStatus();
    }
}
