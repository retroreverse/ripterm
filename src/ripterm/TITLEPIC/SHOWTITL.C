/* Show title. */

extern char TitleEnabled;
extern int TitleShown;

int far TitleScreen() { }

void far ShowTitle(void)
{
    TitleShown = 0;
    if (!!TitleEnabled) {
        TitleScreen();
        TitleShown = 1;
    }
}
