/* Print line. */

extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern int far vsprintf();

/* Local call target for BCC. The object joiner resolves PrintChar in its own module. */
int far PrintChar() { }

/* Print line. Calls PrintChar. */
int far PrintLine(long fmt, int args)
{
    char far *ptr;
    char far *ptr2;  /* Pointer 2 */

    ptr = (char far *)&args;
    vsprintf(WorkBuf, fmt, ptr);
    ptr2 = (*(char far * *)&WorkBuf);
    while ((*(char far *)ptr2) != 0) {
        if (!(PrintChar((*(signed char far *)ptr2)))) {
            return 0;
        }
        (*(int *)(char *)&ptr2)++;
    }
    return 1;
}
