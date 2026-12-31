/* Open the question and answer file and its index. */

extern long VarFile;
extern long VarRecord;
extern char VardbLabel1Ptr[];
extern char VardbLabel1Ptr2[];
extern char VardbLabel1[];
extern char VardbTxtUnableInitializeDa[];
extern char VardbTxtRipterm[];
extern char VardbTxtCantRebuildIndexFi[];
extern char VardbTxtUnableRebuildIndex[];
extern char VardbTxtCantCreateIndex[];
extern char VardbTxtNoIndexHandle[];
extern int DbError;
extern int far Message();
extern int far DbDone();
extern int far DbRepair();
extern long far DbCreate();
extern int far DbReindex();
extern long far DbOpen();
extern long far DbSelect();
extern int far DbInit();
extern int far CloseVariables();
extern int far Quit();

void far OpenVariables(void)
{
    if ((DbInit(4, 256)) != 1) {
        Message(-1, VardbTxtUnableInitializeDa);
        Quit(50);
    }
    if ((VarFile = DbOpen(VardbTxtRipterm))) {
        VarRecord = DbSelect(VarFile, VardbLabel1);
        if ((VarRecord && !DbError) || ((DbRepair(VarFile, 256, 1)) == 1 &&
            (DbReindex(VarFile, VardbLabel1, VardbLabel1Ptr2)) == 1)) {
            return;
        }
        CloseVariables();
        Message(-1, VardbTxtCantRebuildIndexFi);
    } else {
        if (!(VarFile = DbCreate(VardbTxtRipterm, 256, VardbLabel1Ptr))) {
            DbDone();
            Message(-1, VardbTxtUnableRebuildIndex);
        } else {
            if ((DbReindex(VarFile, VardbLabel1, VardbLabel1Ptr2)) != 1) {
                CloseVariables();
                Message(-1, VardbTxtCantCreateIndex);
            } else {
                if ((VarRecord = DbSelect(VarFile, VardbLabel1)) && !DbError) {
                    return;
                }
                CloseVariables();
                Message(-1, VardbTxtNoIndexHandle);
            }
        }
    }
    Quit(50);
}
