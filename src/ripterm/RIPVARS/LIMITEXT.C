/* Limit text. */

extern long far strchr();
extern int far strlen();

long far LimitText(char far *text, int limit)
{
    char far *ptr;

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
