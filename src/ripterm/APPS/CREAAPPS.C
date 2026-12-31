/* Create apps. */

extern char AppTxtRiptermApp[];  /* Display text for CreateApps */
extern char AppTxtCantCreateApplicat[];  /* Display text for CreateApps */
extern char AppFmtCantWriteBlankAppl[];  /* Format template for CreateApps */
extern char AppRecord[];  /* App record shared across routines */
extern int far close();
extern int far open();
extern int far setmem(char far *, int, char);
extern int far write();
extern int far ErrorBox();

/* Create apps. Calls ErrorBox. */
int far CreateApps(void)
{
    int value, j;  /* Result from open */

    if ((value = open(AppTxtRiptermApp, -31998, 128)) == (-1)) {
        ErrorBox(AppTxtCantCreateApplicat);
        return 0;
    }
    setmem(AppRecord, 128, (char)0);
    j = 0;
    do {
        if ((write(value, AppRecord, 128)) != 128) {
            ErrorBox(AppFmtCantWriteBlankAppl, j);
            close(value);
            return 0;
        }
        j++;
    } while (j < 10);
    close(value);
    return 1;
}
