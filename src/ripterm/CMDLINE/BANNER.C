/* Banner. */

extern long Version;  /* Version shared across routines */
extern char CmdlineFmtRiptermExeV77S[];  /* Format template for Banner */
extern char CmdlineTxtRipscripGraphicalT[];  /* Display text for Banner */
extern char CmdlineTxtCopyrightCTelegraf[];  /* Display text for Banner */
extern int far cprintf();
extern int far textcolor();

/* Display the program banner. */
void far Banner(void)
{
    textcolor(14);
    cprintf(CmdlineFmtRiptermExeV77S, Version);
    textcolor(15);
    cprintf(CmdlineTxtRipscripGraphicalT, Version);
    textcolor(7);
    cprintf(CmdlineTxtCopyrightCTelegraf);
}
