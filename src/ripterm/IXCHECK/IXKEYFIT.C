/* Index key size check. */

extern int far IxPageSize();

int far IxKeyFits(int index)
{
    if (((unsigned)(((unsigned)(IxPageSize())) - 28u)) >= (*(unsigned int
        *)&index)) {
        return 1;
    }
    return 0;
}
