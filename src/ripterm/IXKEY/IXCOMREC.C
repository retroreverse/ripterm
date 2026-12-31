/* Index compare record. */

/* Compare index record. */
int far IxCompareRecord(char far *index, long key, int length, long record,
    long target, int size, long position)
{
    int result;  /* Value returned to the caller */

    if ((result = ((int (far *)())(*(long far *)(index + 8)))(key, length,
        target, size))) {
        return result;
    }
    if (record < position) {
        return -1;
    }
    if (record > position) {
        return 1;
    }
    return 0;
}
