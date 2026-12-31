/* Previous index entry. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxBack();
extern int far IxValidFile();
extern int far IxValid();

/* Handle previous in the index tree. Uses IxValid and IxRecord. */
int far IxPrev(char far *index, long record)
{
    int result;  /* Result from IxBack */

    IxOperation = 10;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxBack(index)) != 1) return result;
    return IxRecord(index, record);
}
