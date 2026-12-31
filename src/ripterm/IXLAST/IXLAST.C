/* Last index entry. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxTail();
extern int far IxValidFile();
extern int far IxValid();

/* Handle last in the index tree. Uses IxValid and IxRecord. */
int far IxLast(char far *index, long record)
{
    int result;  /* Result from IxTail */

    IxOperation = 8;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxTail(index)) != 1) return result;
    return IxRecord(index, record);
}
