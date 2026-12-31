/* Install help handler. */

extern long HelpHook;  /* Shared by CallHelp and SetHelp */

/* Set help hook to handler. */
void far SetHelp(long handler)
{
    HelpHook = handler;
}
