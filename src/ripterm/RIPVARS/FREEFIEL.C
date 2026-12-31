/* Free fields. */

extern char FieldList[];
extern int far farfree();

void far FreeFields(void)
{
    int i;

    i = 0;
    do {
        if ((*(long *)&FieldList[i << 2])) {
            farfree((*(long *)&FieldList[i << 2]));
            (*(long *)&FieldList[i << 2]) = 0L;
        }
        i++;
    } while (i < 20);
}
