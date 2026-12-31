/* Free fields. */

extern char FieldList[];  /* Field list shared across routines */
extern int far farfree();

/* Process field events for the free dialog. Calls farfree. */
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
