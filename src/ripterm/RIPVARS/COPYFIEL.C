/* Copy field. */

extern char FieldList[];
extern int far setmem(char far *, int, char);
extern int far strlen();
extern int far strncpy();

void far CopyField(int slot, long text)
{
    int value;

    value = strlen(text);
    if (value > 60) {
        value = 60;
    }
    setmem((char far *)(*(long *)&FieldList[slot << 2]), 61, (char)0);
    strncpy((*(long *)&FieldList[slot << 2]), text, value);
}
