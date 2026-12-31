/* Trim leading blanks. */

extern unsigned far strlen();

/* Trim left. Calls strlen. */
long far TrimLeft(char far *text)
{
    int len, j;  /* Result from strlen */

    if (!text) {
        return 0L;
    }
    len = strlen(text);
    while (len && (*(char far *)text) == 32) {
        j = 1;
        while (j <= len) {
            text[j - 1] = (*(char far *)(text + j));
            j++;
        }
        len--;
    }
    return text;
}
