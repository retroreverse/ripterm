/* Skip leading spaces. */

long far SkipSpaces(char far *text)
{
    while (text && (*(char far *)text) != 0 && (*(char far *)text) == 32) {
        (*(int *)(char *)&text)++;
    }
    return (text && (*(char far *)text) != 0) ? (long)text : 0L;
}
