/* Last index entry. */

extern int IxOperation;
extern int far IxRecord();
extern int far IxTail();
extern int far IxValidFile();
extern int far IxValid();

int far IxLast(char far *index, long record)
{
    int result;

    IxOperation = 8;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxTail(index)) != 1) return result;
    return IxRecord(index, record);
}
