/* Index has left. */

int far IxHasLeft(long index, int page)
{
    if (index && page > (-1)) {
        return 1;
    }
    return 0;
}
