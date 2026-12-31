/* Check for adjoining free blocks, allowing for the size word. */

/* Check for adjoining free blocks, allowing for the size word. Called by DbCombine. */
int far DbAdjacent(long pos, int size, long next)
{
    return pos + size + 2 == next;
}
