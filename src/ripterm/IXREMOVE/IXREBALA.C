/* Index rebalance. */

extern int far IxJoin();
extern int far IxMerge();
extern int far IxChild();
extern int far IxNeighbor();

/* Handle rebalance in the index tree. Uses IxChild and IxJoin. */
int far IxRebalance(char far *index, long page, long key)
{
    int temp;
    long offset;  /* Displacement */
    int temp2;

    if ((IxChild(index, page, (char far *)&offset)) == (-1)) {
        return -1;
    }
    if ((IxNeighbor(index, page, (char far *)&temp2)) == (-1)) {
        return -1;
    }
    if (offset != (-1L) && !temp2) {
        if ((IxNeighbor(index, key, (char far *)&temp2)) == (-1)) {
            return -1;
        }
        if (!temp2) {
            if ((IxMerge(index, key)) == (-1)) {
                return -1;
            }
            return 3;
        }
    }
    if ((temp = IxJoin(index, page, key)) == (-1)) {
        return -1;
    }
    if (((unsigned)(((unsigned)(((*(unsigned int far *)(*(char far * far
        *)(index + 4))) - 16u) * 3)) >> 2)) > (*(unsigned int *)&temp)) {
        if ((IxMerge(index, key)) == (-1)) {
            return -1;
        }
        return 3;
    }
    return 1;
}
