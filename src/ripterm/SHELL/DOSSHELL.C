/* DOS shell. */

extern char DosShellFlag[];
extern int far RunProgram();

void far DosShell(void)
{
    RunProgram(DosShellFlag, 0);
}
