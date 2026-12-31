/* Close variables. */

extern long VarFile;
extern long VarRecord;
extern int far DbDone();
extern int far DbClose();

void far CloseVariables(void)
{
    if (VarFile) {
        DbClose(VarFile);
        DbDone();
    }
    VarFile = 0L;
    VarRecord = 0L;
}
