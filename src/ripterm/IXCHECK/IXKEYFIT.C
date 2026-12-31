/* Index key size check. */

extern int far IxPageSize();

/* Handle key fits in the index tree. Calls IxPageSize. */
int far IxKeyFits(int index)
{
    if (((unsigned)(((unsigned)(IxPageSize())) - 28u)) >= (*(unsigned int
        *)&index)) {
        return 1;
    }
    return 0;
}
