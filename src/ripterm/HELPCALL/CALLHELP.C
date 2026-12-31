/* Context help hook. */

extern long HelpHook;  /* Shared by CallHelp and SetHelp */
extern int far WarningBell();

/* Call help. Calls WarningBell. */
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
