/* Edit apps. */

extern char AppExtension[];
extern char AppTemplate[];
extern char App123456789012345678Ptr[];
extern char AppTxtCantOpenApplicatio[];
extern char AppFmtCantReadApplicatio[];
extern char AppTxtEditApplications[];
extern char AppFmtCantWriteApplicati[];
extern char AppRecord[];
extern char AppCommand[];
extern char AppData[];
extern int AppMode;
extern int far close();
extern int far strcpy();
extern int far Trim();
extern int far Choose();
extern int far Message();
extern int far EditApp();

int far OpenApps() { }
int far ReadApp() { }
int far WriteApp() { }
int far ListApps() { }

void far EditApps(void)
{
    int value, j;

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
