/* Run app menu. */

extern char App123456789012345678Ptr[];
extern char AppTxtCantOpenApplicatio[];
extern char AppTxtApplicationExecuti[];
extern char AppFmtCantReadApplicatio[];
extern char AppCommand[];
extern int AppFlags;
extern int far close();
extern int far ExpandHost();
extern int far DosShell();
extern int far RunProgram();
extern int far Trim();
extern int far Choose();
extern int far Message();
extern int far OpenApps();
extern int far ReadApp();
extern int far ListApps();

void far RunAppMenu(void)
{
    int value, pos;
    char buf[256];

    if ((value = OpenApps()) == (-1)) {
        Message(-1, AppTxtCantOpenApplicatio);
    } else {
        if (!(ListApps(value))) {
            close(value);
            return;
        }
        pos = Choose(164, 90, 11, App123456789012345678Ptr,
            AppTxtApplicationExecuti, 0, 563);
        if (pos == (-1) || pos >= 10) {
            close(value);
            return;
        }
        if (!(ReadApp(value, pos))) {
            Message(-1, AppFmtCantReadApplicatio, pos);
            close(value);
            return;
        }
        Trim(AppCommand);
        if ((*(char *)AppCommand) == 0) {
            DosShell();
            return;
        }
        ExpandHost(AppCommand, buf, 256);
        RunProgram(buf, AppFlags);
    }
}
