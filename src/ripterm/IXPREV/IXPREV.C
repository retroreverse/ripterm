/* Previous index entry. */

extern int IxOperation;
extern int far IxRecord();
extern int far IxBack();
extern int far IxValidFile();
extern int far IxValid();

int far IxPrev(char far *index, long record)
{
    int result;

    IxOperation = 10;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxBack(index)) != 1) return result;
    return IxRecord(index, record);
}
