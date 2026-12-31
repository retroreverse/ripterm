/* Remove line terminators. */

extern unsigned far strlen();

/* Strip end of line. Calls strlen. */
long far StripEol(char far *text)
{
    int len;  /* Result from strlen */

    len = strlen(text);
    if (len && ((text[len - 1]) == 13 || (text[len - 1]) == 10)) {
        len--;
        (*(char far *)(text + len)) = 0;
    }
    if (len && ((text[len - 1]) == 13 || (text[len - 1]) == 10)) {
        len--;
        (*(char far *)(text + len)) = 0;
    }
    return text;
}
