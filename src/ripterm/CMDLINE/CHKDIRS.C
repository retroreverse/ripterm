/* Check dirs. */

extern char CmdlineTxtIcons[];  /* Display text for CheckDirs */
extern char CmdlineTxtFonts[];  /* Display text for CheckDirs */

/* Local call target for BCC. The object joiner resolves InstallIcons in its own module. */
int far InstallIcons() { }
/* Local call target for BCC. The object joiner resolves InstallFonts in its own module. */
int far InstallFonts() { }
/* Local call target for BCC. The object joiner resolves TestDir in its own module. */
int far TestDir() { }

/* Check dirs. Uses TestDir and InstallFonts. */
int far CheckDirs(void)
{
    if (TestDir(CmdlineTxtIcons)) {
        return InstallIcons();
    }
    if (TestDir(CmdlineTxtFonts)) {
        return InstallFonts();
    }
    return 1;
}
