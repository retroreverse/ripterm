/* Look up a key and return the record position. */

extern int IxOperation;
extern int far IxRecord();
extern int far IxSearch();
extern int far IxValidFile();
extern int far IxValid();
extern int far IxEqual();

int far IxFind(char far *index, long key, int length, long record)
{
    int result;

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
