/* Forward list traversal. */

/* List next. */
int far ListNext(char far *node, int count)
{
    int i;

    if (!node) {
        return 0;
    }
    i = 0;
    while (i < count && node) {
        node = (*(char far * far *)node);
        i++;
    }
    if (i < count) return 0;
    else if (!node) return 0;
    else if (*(long far *)node) return 1;
    else return 0;
}
