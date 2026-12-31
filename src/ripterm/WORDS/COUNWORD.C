/* Word count. */

extern long far WordEnd();
extern long far SkipSpaces();

/* Count words. Calls WordEnd and SkipSpaces. */
int far CountWords(char far *text)
{
    int i;

    i = 0;
    if (!text) {
        return 0;
    }
    while (text && (*(char far *)text) != 0) {
        text = (char far *)WordEnd(SkipSpaces(text));
        i++;
    }

    return i;
}
