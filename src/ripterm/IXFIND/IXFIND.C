/* Look up a key and return the record position. */

extern int IxOperation;  /* Index operation shared across routines */
extern int far IxRecord();
extern int far IxSearch();
extern int far IxValidFile();
extern int far IxValid();
extern int far IxEqual();

/* Handle find in the index tree. Uses IxValid and IxEqual. */
int far IxFind(char far *index, long key, int length, long record)
{
    int result;  /* Result from IxSearch */

    IxOperation = 17;
    if (!(IxValid(index)) || !(IxValidFile((*(long far *)(index + 4))))) {
        return -1;
    }
    if ((result = IxSearch(index, key, length, 0L)) != 1) {
        return result;
    }
    IxRecord(index, record);
    if ((IxEqual(index, key, length)) == 1) {
        return 2;
    }
    return 3;
}
