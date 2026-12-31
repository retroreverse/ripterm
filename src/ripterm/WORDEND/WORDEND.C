/* Word boundary. */

long far WordEnd(char far *text)
{
    while (text && (*(char far *)text) != 0 && (*(char far *)text) != 32) {
        (*(int *)(char *)&text)++;
    }
    return text;
}
