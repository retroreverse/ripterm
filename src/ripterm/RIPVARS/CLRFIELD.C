/* Clear fields. */

extern char FieldList[];  /* Field list shared across routines */
extern int far setmem(char far *, int, char);

/* Process field events for the clear dialog. Calls setmem. */
void far ClearFields(void)
{
    int i;

    i = 0;
    do {
        setmem((char far *)(*(long *)&FieldList[i << 2]), 61, (char)0);
        i++;
    } while (i < 20);
}
