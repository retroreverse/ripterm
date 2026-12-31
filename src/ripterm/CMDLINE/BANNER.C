/* Banner. */

extern long Version;
extern char CmdlineFmtRiptermExeV77S[];
extern char CmdlineTxtRipscripGraphicalT[];
extern char CmdlineTxtCopyrightCTelegraf[];
extern int far cprintf();
extern int far textcolor();

void far Banner(void)
{
    textcolor(14);
    cprintf(CmdlineFmtRiptermExeV77S, Version);
    textcolor(15);
    cprintf(CmdlineTxtRipscripGraphicalT, Version);
    textcolor(7);
    cprintf(CmdlineTxtCopyrightCTelegraf);
}
