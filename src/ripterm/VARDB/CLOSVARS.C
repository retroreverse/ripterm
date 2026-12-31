/* Close variables. */

extern long VarFile;  /* Variable file shared across routines */
extern long VarRecord;  /* Variable record shared across routines */
extern int far DbDone();
extern int far DbClose();

/* Close variables. Calls DbClose and DbDone. */
void far CloseVariables(void)
{
    if (VarFile) {
        DbClose(VarFile);
        DbDone();
    }
    VarFile = 0L;
    VarRecord = 0L;
}
