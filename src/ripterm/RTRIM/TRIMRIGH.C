/* Trim trailing blanks. */

extern unsigned far strlen();

/* Trim right. Calls strlen. */
long far TrimRight(char far *text)
{
    int len;  /* Result from strlen */

    if (!text) {
        return 0L;
    }
    len = strlen(text);
    while (len && (text[len - 1]) == 32) {
        len--;
        (*(char far *)(text + len)) = 0;
    }
    return text;
}
