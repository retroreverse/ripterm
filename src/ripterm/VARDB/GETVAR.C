/* Return the text of a saved variable. */

extern int VarFile, VarFileSeg, VarRecord, VarRecordSeg;
extern char GetVariableBuf[], ButtonImagePart3[];
extern int far DbRead();
extern int far DbFind();

#define FILE_HANDLE VarFile, VarFileSeg
#define RECORD_HANDLE VarRecord, VarRecordSeg

char far *GetVariable(char far *name)
{
    char far *key[2];
    char far *fields[4];

    if ((VarFile | VarFileSeg) && (VarRecord | VarRecordSeg)) {
        key[0] = name;
        key[1] = 0;
        if (DbFind(FILE_HANDLE, RECORD_HANDLE, key) == 2 &&
            DbRead(FILE_HANDLE, RECORD_HANDLE, fields, GetVariableBuf,
                   (unsigned)ButtonImagePart3) == 1)
            return fields[2];
    }
    return 0;
}
