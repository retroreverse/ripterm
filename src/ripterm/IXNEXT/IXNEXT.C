/* Next index entry. */

extern int IxOperation;
extern int far IxRecord();
extern int far IxStep();
extern int far IxValidFile();
extern int far IxValid();

int far IxNext(char far *index, long record)
{
    int result;

    IxOperation = 9;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxStep(index)) != 1) return result;
    return IxRecord(index, record);
}
