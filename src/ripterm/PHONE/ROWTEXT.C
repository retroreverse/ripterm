/* Row text. */

extern char PhoneRow[];
extern int far strcpy();
extern int far TrimRight();
extern int far TrimLeft();

int far RowText(int entry)
{
    char buf[128];

    strcpy(buf, (*(long *)&PhoneRow[entry * 56]));
    TrimLeft(buf);
    TrimRight(buf);
    if (!(*(signed char *)buf)) {
        return 1;
    }
    return 0;
}
