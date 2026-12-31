/* Skip field. */

/* Determine the skip field. Called by HostChoice. */
long far SkipField(char far *text)
{
    if (text) {
        if (!(*(signed char far *)text)) {
            return 0L;
        check:;
            if ((*(char far *)text) == 44) {
                return text;
            }
            if ((*(char far *)text) == 64) {
                return text;
            }
            if ((*(char far *)text) == 41 && (*(char far *)(text + 1)) == 41) {
                return 0L;
            }
            (*(int *)(char *)&text)++;
        }
        if ((*(char far *)text) != 0) {
            goto check;
        }
    }
    return 0L;
}
