/* Edit apps. */

extern char AppExtension[];  /* App extension shared across routines */
extern char AppTemplate[];  /* Shared by EditApps and RunExtension */
extern char App123456789012345678Ptr[];  /* App123456789012345678 pointer shared across routines */
extern char AppTxtCantOpenApplicatio[];  /* Display text for EditApps */
extern char AppFmtCantReadApplicatio[];  /* Format template for EditApps */
extern char AppTxtEditApplications[];  /* Display text for EditApps */
extern char AppFmtCantWriteApplicati[];  /* Format template for EditApps */
extern char AppRecord[];  /* App record shared across routines */
extern char AppCommand[];  /* App command shared across routines */
extern char AppData[];  /* Shared by EditApps and InitTerminal */
extern int AppMode;  /* App mode shared across routines */
extern int far close();
extern int far strcpy();
extern int far Trim();
extern int far Choose();
extern int far Message();
extern int far EditApp();

/* Local call target for BCC. The object joiner resolves OpenApps in its own module. */
int far OpenApps() { }
/* Local call target for BCC. The object joiner resolves ReadApp in its own module. */
int far ReadApp() { }
/* Local call target for BCC. The object joiner resolves WriteApp in its own module. */
int far WriteApp() { }
/* Local call target for BCC. The object joiner resolves ListApps in its own module. */
int far ListApps() { }

/* Edit apps. Uses OpenApps and WriteApp. */
void far EditApps(void)
{
    int value, j;  /* Result from OpenApps */

    if ((value = OpenApps()) == (-1)) {
        Message(-1, AppTxtCantOpenApplicatio);
    } else {
        if (ListApps(value)) {
            j = 0;
        resume:;
            do {
                j = Choose(164, 90, 11, App123456789012345678Ptr,
                    AppTxtEditApplications, j, 563);
                if (j == (-1) || j >= 10) {
                    goto doclose;
                }
                if (!(ReadApp(value, j))) {
                    Message(-1, AppFmtCantReadApplicatio, j);
                    goto doclose;
                }
            } while (!(EditApp(j)));
            Trim(AppRecord);
            Trim(AppCommand);
            Trim(AppData);
            if (WriteApp(value, j)) {
                goto check;
            }
            Message(-1, AppFmtCantWriteApplicati, j);
        }
    doclose:;
        close(value);
        return;
    check:;
        if ((*(char *)AppRecord) != 0) {
            strcpy((*(long *)&App123456789012345678Ptr[j << 2]), AppRecord);
        }
        (*(int *)&AppTemplate[j * 6]) = AppMode;
        strcpy(&AppExtension[j * 6], AppData);
        goto resume;
    }
}
