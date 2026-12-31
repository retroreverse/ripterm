/* Context help hook. */

extern long HelpHook;
extern int far WarningBell();

int far CallHelp(int topic)
{
    if (HelpHook) {
        ((int (far *)())HelpHook)(topic);
        return 1;
    } else {
        WarningBell();
        return 0;
    }
}
