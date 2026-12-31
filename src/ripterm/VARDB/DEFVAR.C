/* Define variable. */

extern char VardbTxtDefineWhatTextVari[];
extern char VardbTxtInvalidVariableNam[];
extern char VardbFmtEnterInformationS[];
extern char VardbTxtStoreInfoDatabase[];
extern char VardbTxtInformation[];
extern char VardbFmtInformationSStored[];
extern char VardbTxtCantSaveDatabase[];
extern int far strupr();
extern int far ValidName();
extern int far SetVar();
extern int far StoreVar();
extern int far Trim();
extern int far YesNo();
extern long far Format();
extern int far Message();
extern int far Prompt();
extern int far LowMemory();

void far DefineVariable(void)
{
    int temp;
    char buf[20];
    char buf2[62];

    (*(char *)buf) = 0;
    (*(char *)buf2) = 0;
    for (;;) {
        if (!(Prompt(175, 40, buf, 12, VardbTxtDefineWhatTextVari, 540))) {
            return;
        }
        strupr(buf);
        Trim(buf);
        if (ValidName(buf)) {
            break;
        }
        Message(543, VardbTxtInvalidVariableNam);
    }
    if (Prompt(50, 30, buf2, 60, Format(VardbFmtEnterInformationS, buf), 541)
        && (temp = YesNo(150, 50, VardbTxtStoreInfoDatabase, 0, 542)) !=
        (-1)) {
        if (!temp) {
            if (!(SetVar(buf, buf2))) {
                LowMemory(0L, VardbTxtInformation);
                return;
            }
            Message(-1, VardbFmtInformationSStored, buf);
        } else {
            if (!(StoreVar(buf, buf2))) {
                Message(-1, VardbTxtCantSaveDatabase);
            } else {
                Message(-1, VardbFmtInformationSStored, buf);
            }
        }
    }
}
