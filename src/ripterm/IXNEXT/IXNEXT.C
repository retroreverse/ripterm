/* Next index entry. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxStep();
extern int far IxValidFile();
extern int far IxValid();

/* Handle next in the index tree. Uses IxValid and IxRecord. */
int far IxNext(char far *index, long record)
{
    int result;  /* Result from IxStep */

    IxOperation = 9;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxStep(index)) != 1) return result;
    return IxRecord(index, record);
}
