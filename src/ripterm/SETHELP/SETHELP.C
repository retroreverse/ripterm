/* Install help handler. */

extern long HelpHook;

void far SetHelp(long handler)
{
    HelpHook = handler;
}
