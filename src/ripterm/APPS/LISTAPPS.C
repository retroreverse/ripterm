/* List apps. */

extern char App123456789012345678Ptr[];
extern char AppFmtCantReadApplicatio[];
extern char AppFmtApplicationD[];
extern char AppRecord[];
extern int far sprintf();
extern int far strcpy();
extern int far Message();

int far ReadApp() { }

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
