/* Index leaf right. */

extern int far IxPutKey();
extern int far IxParentKey();
extern int far IxDropKey();

/* Handle leaf right in the index tree. Uses IxParentKey and IxDropKey. */
int far IxLeafRight(long index, char far *page, char far *key, int slot, char
    far *size)
{
    int result, j, count;  /* Value returned to the caller, Result from IxParentKey */
    char buf[16];  /* Working buffer */

    result = 1;
    j = (*(int far *)(key + 12)) - 1;
    while (j >= slot) {
        (*(long *)buf) = (long)(key + (*(int far *)(key + (j << 3) + 16)));
        (*(int *)(buf + 4)) = (*(int far *)(key + (j << 3) + 18));
        (*(long *)(buf + 6)) = (*(long far *)(key + (j << 3) + 20));
        (*(int *)(buf + 10)) = (*(int far *)(page + 10));
        if ((count = IxParentKey(index, buf, size, 0)) == (-1)) {
            return -1;
        }
        if (count == 1) {
            break;
        }
        if ((IxPutKey(index, buf, (*(long far *)(key + 8)), size, 0)) ==
            (-1)) {
            return -1;
        }
        IxDropKey(index, (*(long far *)(size + 4)), key, j);
        result = 4;
        if ((count = IxParentKey(index, page, key, slot)) == (-1)) {
            return -1;
        }
        if (!count) {
            if ((IxPutKey(index, page, (*(long far *)(size + 4)), key, slot))
                == (-1)) {
                return -1;
            }
            result = 5;
            break;
        }
        j--;
    }
    if (result != 5 && (*(int far *)(key + 12)) == slot) {
        if ((count = IxParentKey(index, page, size, 0)) == (-1)) {
            return -1;
        }
        if (!count) {
            if ((IxPutKey(index, page, (*(long far *)(key + 8)), size, 0)) ==
                (-1)) {
                return -1;
            }
            result = 5;
        }
    }
    return result;
}
