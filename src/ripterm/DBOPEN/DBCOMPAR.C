/* Compare text keys and binary free space keys. */

#include <string.h>

extern char PositionTag, SizeTag;  /* Used together in DbCompare */

/* Compare text keys and binary free space keys. Calls memcmp and memicmp. */
int far DbCompare(char *left, int len, char *right, int size)
{
    int order;  /* Result from memcmp */

    if (!len)
        return !size ? 0 : -1;
    if (!size)
        return 1;
    if (*left == PositionTag || *left == SizeTag)
        order = memcmp(left, right, len < size ? len : size);
    else
        order = memicmp(left, right, len < size ? len : size);
    if (order < 0)
        return -1;
    if (order > 0)
        return 1;
    return len == size ? 0 : len < size ? -1 : 1;
}
