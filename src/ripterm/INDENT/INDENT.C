/* Leading space count. */

extern unsigned far strlen();

/* Determine the indent. Calls strlen. */
int far Indent(char far *text)
{
    int i, j;
    int length;  /* Result from strlen */

    i = 0;
    length = strlen(text);
    j = 0;
    while (j < length) {
        if ((*(char far *)(text + j)) != 32) {
            break;
        }
        j++;
        i++;
    }
    return i;
}
