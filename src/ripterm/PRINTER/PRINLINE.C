/* Print line. */

extern long WorkBuf;
extern int far vsprintf();

int far PrintChar() { }

int far PrintLine(long fmt, int args)
{
    char far *ptr;
    char far *ptr2;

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
