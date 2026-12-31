/* Current index position. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxValidFile();
extern int far IxValid();

/* Handle current in the index tree. Uses IxValid and IxRecord. */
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
