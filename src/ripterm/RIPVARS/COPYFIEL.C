/* Copy field. */

extern char FieldList[];  /* Field list shared across routines */
extern int far setmem(char far *, int, char);
extern int far strlen();
extern int far strncpy();

/* Copy field. Uses strlen and strncpy. */
void far CopyField(int slot, long text)
{
    int value;  /* Result from strlen */

    value = strlen(text);
    if (value > 60) {
        value = 60;
    }
    setmem((char far *)(*(long *)&FieldList[slot << 2]), 61, (char)0);
    strncpy((*(long *)&FieldList[slot << 2]), text, value);
}
