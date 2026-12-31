/* Clear fields. */

extern char FieldList[];
extern int far setmem(char far *, int, char);

void far ClearFields(void)
{
    int i;

    i = 0;
    do {
        setmem((char far *)(*(long *)&FieldList[i << 2]), 61, (char)0);
        i++;
    } while (i < 20);
}
