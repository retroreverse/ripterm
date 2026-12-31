/* Count occurrences of a character. */

/* Count occurrences of a character. */
int far CountChar(char far *text, char ch)
{
    int i;

    i = 0;
    while (text && (*(char far *)text) != 0) {
        if ((*(char far *)(text++)) == ch) {
            i++;
        }
    }
    return i;
}
