/* Check for adjoining free blocks, allowing for the size word. */

int far DbAdjacent(long pos, int size, long next)
{
    return pos + size + 2 == next;
}
