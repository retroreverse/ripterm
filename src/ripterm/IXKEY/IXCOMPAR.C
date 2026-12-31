/* Compare index keys without regard to case. */

#include <string.h>

/* Compare index keys without regard to case. Calls memicmp. */
int far IxCompare(char *left, int len, char *right, int size)
{
    int order;  /* Result from memicmp */

    if (!len)
        return !size ? 0 : -1;
    if (!size)
        return 1;
    order = memicmp(left, right, len < size ? len : size);
    if (order < 0)
        return -1;
    if (order > 0)
        return 1;
    return len == size ? 0 : len < size ? -1 : 1;
}
