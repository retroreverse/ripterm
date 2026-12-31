/* Close help. */

extern long HelpFile;
extern int far close();
extern int far farfree();

void far CloseHelp(char far *helpFile)
{
    if (helpFile) {
        HelpFile = (*(long *)&helpFile);
        close((*(int far *)helpFile));
        farfree(helpFile);
    }
}
