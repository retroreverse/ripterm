/* List apps. */

extern char App123456789012345678Ptr[];  /* App123456789012345678 pointer shared across routines */
extern char AppFmtCantReadApplicatio[];  /* Format template for EditApps */
extern char AppFmtApplicationD[];  /* Format template for ListApps */
extern char AppRecord[];  /* App record shared across routines */
extern int far sprintf();
extern int far strcpy();
extern int far Message();

/* Local call target for BCC. The object joiner resolves ReadApp in its own module. */
int far ReadApp() { }

/* List apps. Calls ReadApp and Message. */
int far ListApps(int value)
{
    int i;

    i = 0;
    do {
        if (!(ReadApp(value, i))) {
            Message(-1, AppFmtCantReadApplicatio, i);
            return 0;
        }
        if ((*(char *)AppRecord) != 0) {
            strcpy((*(long *)&App123456789012345678Ptr[i << 2]), AppRecord);
        } else {
            sprintf((*(long *)&App123456789012345678Ptr[i << 2]),
                AppFmtApplicationD, i);
        }
        i++;
    } while (i < 10);
    return 1;
}
