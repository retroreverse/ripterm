/* Leading space count. */

extern unsigned far strlen();

int far Indent(char far *text)
{
    int i, j;
    int length;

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
