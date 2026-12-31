/* Current index position. */

extern int IxOperation;
extern int far IxRecord();
extern int far IxValidFile();
extern int far IxValid();

int far IxCurrent(char far *index, long record)
{
    IxOperation = 11;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((*(int far *)(index + 12)) != 1) {
        return (*(int far *)(index + 12));
    }
    return IxRecord(index, record);
}
