/* Set phone row. */

extern char PhoneRow[];
extern char SetPhoneRowData[];
extern int far setmem(char far *, int, char);
extern int far strncpy();
extern long far Format();

long far SetPhoneRow(int row, long text)
{
    setmem((char far *)(*(long *)&PhoneRow[row * 56]), 62, (char)0);
    strncpy((*(long *)&PhoneRow[row * 56]), Format(SetPhoneRowData, text), 61);
    return (*(long *)&PhoneRow[row * 56]);
}
