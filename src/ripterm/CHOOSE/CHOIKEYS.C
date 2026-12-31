/* Choice keys. */

extern int far setmem(char far *, int, char);
extern long far strchr();
extern int far toupper();

int far ChoiceKeys(int value, char far *dest, char far *src)
{
    int i;
    int result;
    char far *cursor;

    result = 0;
    setmem(src, value, (char)0);
    i = 0;
    for (; i < value; i++) {
        if ((cursor = (char far *)strchr((*(long far *)(dest + (i << 2))),
            126)) || (cursor = (char far *)strchr((*(long far *)(dest + (i <<
            2))), 95))) {
            (*(char far *)(src + i)) = (char)(toupper((*(signed char far
                *)(cursor + 1))));
            result++;
        }
    }
    return result;
}
