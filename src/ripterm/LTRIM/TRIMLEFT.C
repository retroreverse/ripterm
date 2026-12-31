/* Trim leading blanks. */

extern unsigned far strlen();

long far TrimLeft(char far *text)
{
    int len, j;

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
