/* Run app. */

extern char DataSecurity;  /* Data security shared across routines */
extern char AppTxtCantOpenApplicatio[];  /* Display text for EditApps */
extern char AppFmtCantReadApplicatio[];  /* Format template for EditApps */
extern char AppFmtApplicationDCannot[];  /* Format template for RunApp */
extern char AppFmtRunS[];  /* Format template for RunApp */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern char AppCommand[];  /* App command shared across routines */
extern int AppMode;  /* App mode shared across routines */
extern int AppFlags;  /* App flags shared across routines */
extern int far close();
extern int far sprintf();
extern int far ExpandHost();
extern int far RunProgram();
extern int far Trim();
extern int far YesNo();
extern int far Message();
extern int far OpenApps();
extern int far ReadApp();

/* Run app. Uses OpenApps and RunProgram. */
void far RunApp(int value)
{
    int value2;  /* Result from OpenApps */
    int temp;
    char buf[256];  /* Passed to RunProgram */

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
