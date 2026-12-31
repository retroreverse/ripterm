/* Check dirs. */

extern char CmdlineTxtIcons[];
extern char CmdlineTxtFonts[];

int far InstallIcons() { }
int far InstallFonts() { }
int far TestDir() { }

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
