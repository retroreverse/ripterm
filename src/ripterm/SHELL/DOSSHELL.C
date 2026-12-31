/* DOS shell. */

extern char DosShellFlag[];  /* Referenced by DosShell */
extern int far RunProgram();

/* Handle DOS shell. Calls RunProgram. */
void far DosShell(void)
{
    RunProgram(DosShellFlag, 0);
}
