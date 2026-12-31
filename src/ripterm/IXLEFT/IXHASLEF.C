/* Index has left. */

/* Handle has left in the index tree. Called by IxTryLeft. */
int far IxHasLeft(long index, int page)
{
    if (index && page > (-1)) {
        return 1;
    }
    return 0;
}
