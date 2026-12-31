/* Compare both the key and the record position. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxSearch();
extern int far IxValidFile();
extern int far IxValid();
extern int far IxEqual();

/* Compare both the key and the record position. Uses IxValid and IxEqual. */
int far IxLocate(char far *index, long key, int length, char far *record)
{
    int result;  /* Result from IxSearch */
    long offset;  /* Displacement */

    IxOperation = 18;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxSearch(index, key, length, (*(long far *)record))) == 1) {
        IxRecord(index, (char far *)&offset);
        if ((IxEqual(index, key, length)) == 1 && (*(long far *)record) ==
            offset) {
            result = 2;
        } else {
            result = 3;
        }
        (*(long far *)record) = offset;
    }
    return result;
}
