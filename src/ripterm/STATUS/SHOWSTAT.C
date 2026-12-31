/* Show status. */

extern int StatusVisible;

int far ToggleStatus() { }

void far ShowStatus(void)
{
    if (!StatusVisible) {
        ToggleStatus();
    }
}
