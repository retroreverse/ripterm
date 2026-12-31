/* Remove line terminators. */

extern unsigned far strlen();

long far StripEol(char far *text)
{
    int len;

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
