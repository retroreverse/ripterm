/* Run app. */

extern char DataSecurity;
extern char AppTxtCantOpenApplicatio[];
extern char AppFmtCantReadApplicatio[];
extern char AppFmtApplicationDCannot[];
extern char AppFmtRunS[];
extern char far *WorkBuf;
extern char AppCommand[];
extern int AppMode;
extern int AppFlags;
extern int far close();
extern int far sprintf();
extern int far ExpandHost();
extern int far RunProgram();
extern int far Trim();
extern int far YesNo();
extern int far Message();
extern int far OpenApps();
extern int far ReadApp();

void far RunApp(int value)
{
    int value2;
    int temp;
    char buf[256];

    if ((value2 = OpenApps()) == (-1)) {
        Message(-1, AppTxtCantOpenApplicatio);
    } else {
        if (!(ReadApp(value2, value))) {
            Message(-1, AppFmtCantReadApplicatio, value);
        } else {
            Trim(AppCommand);
            if ((*(char *)AppCommand) == 0) {
                Message(-1, AppFmtApplicationDCannot, value);
            } else {
                temp = DataSecurity;
                DataSecurity = 1;
                ExpandHost(AppCommand, buf, 256);
                if (temp && AppMode == 1) {
                    sprintf(WorkBuf + 20000, AppFmtRunS, buf);
                    if ((YesNo(25, 25, WorkBuf + 20000, 0, -1)) <= 0) {
                        goto resume;
                    }
                }
                RunProgram(buf, AppFlags);
            resume:;
                DataSecurity = (*(char *)(char *)&temp);
            }
        }
        close(value2);
    }
}
