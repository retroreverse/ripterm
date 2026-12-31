/* Store a variable while the port is paused. */

typedef struct {
    char driver[106];  /* Driver */
    void(far *pause)();  /* Pause callback */
} Port;

extern int ComPort, ComPortSeg;  /* Used together in HostChoice */
extern int VarFile, VarFileSeg, VarRecord, VarRecordSeg;  /* Used together in GetVariable */
extern char PutVariableFlag[], VardbTxtCannotStoreStoring[];  /* Used together in PutVariable */
extern int far Message();
extern int far DbUpdate();
extern int far DbFlush();
extern int far DbWrite();
extern int far DbFind();

#define FILE_HANDLE VarFile, VarFileSeg
#define RECORD_HANDLE VarRecord, VarRecordSeg
#define PORT (*(Port far **)&ComPort)

/* Store a variable while the port is paused. Uses DbFind and DbWrite. */
int far PutVariable(char far *name, char far *value)
{
    int result;  /* Result from DbFind */
    char far *key[2];  /* Key code */
    char far *fields[4];  /* Fields */

    if ((VarFile | VarFileSeg) && (VarRecord | VarRecordSeg)) {
        PORT->pause(ComPort, ComPortSeg, 1);
        key[0] = name;
        key[1] = 0;
        fields[0] = name;
        fields[1] = PutVariableFlag;
        fields[2] = value;
        fields[3] = 0;
        result = DbFind(FILE_HANDLE, RECORD_HANDLE, key);
        if (result == -1)
            Message(-1, VardbTxtCannotStoreStoring);
        else if (result == 2) {
            if (DbUpdate(FILE_HANDLE, RECORD_HANDLE, fields) == 1) {
            saved:
                DbFlush(FILE_HANDLE);
                PORT->pause(ComPort, ComPortSeg, 0);
                return 1;
            }
        } else if (result == 3 &&
                   DbWrite(FILE_HANDLE, RECORD_HANDLE, fields) == 1)
            goto saved;
        PORT->pause(ComPort, ComPortSeg, 0);
    }
    return 0;
}
