/* Row text. */

extern char PhoneRow[];  /* Phone row shared across routines */
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();

/* Determine the row text. Calls TrimLeft and TrimRight. */
int far RowText(int entry)
{
    char buf[128];  /* Passed to strcpy */

    strcpy(buf, (*(long *)&PhoneRow[entry * 56]));
    TrimLeft(buf);
    TrimRight(buf);
    if (!(*(signed char *)buf)) {
        return 1;
    }
    return 0;
}
