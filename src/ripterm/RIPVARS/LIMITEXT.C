/* Limit text. */

extern long far strchr();
extern int far strlen();

/* Determine the limit text. Calls strlen and strchr. */
long far LimitText(char far *text, int limit)
{
    char far *ptr;  /* Result from strchr */

    if (!text) {
        return 0L;
    }
    if (((unsigned)(strlen(text))) > ((unsigned)limit)) {
        (*(char far *)(text + limit)) = 0;
    }
    if (!(ptr = (char far *)strchr(text, 13))) {
        ptr = (char far *)strchr(text, 10);
    }
    if (ptr) {
        (*(char far *)ptr) = 0;
    }
    return text;
}
