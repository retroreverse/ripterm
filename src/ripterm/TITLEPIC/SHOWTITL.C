/* Show title. */

extern char TitleEnabled;  /* Title enabled shared across routines */
extern int TitleShown;  /* Shared by ShowTitle and WaitTitle */

/* Local call target for BCC. The object joiner resolves TitleScreen in its own module. */
int far TitleScreen() { }

/* Show title. Calls TitleScreen. */
void far ShowTitle(void)
{
    TitleShown = 0;
    if (!!TitleEnabled) {
        TitleScreen();
        TitleShown = 1;
    }
}
