/* Close help. */

extern long HelpFile;  /* Help file shared across routines */
extern int far close();
extern int far farfree();

/* Close help. Calls close and farfree. */
void far CloseHelp(char far *helpFile)
{
    if (helpFile) {
        HelpFile = (*(long *)&helpFile);
        close((*(int far *)helpFile));
        farfree(helpFile);
    }
}
