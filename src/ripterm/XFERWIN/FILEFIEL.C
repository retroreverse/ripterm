/* File field. */

extern char far *XferWindow;
extern int far setmem(char far *, int, char);
extern int far strncpy();

int far FieldText() { }

void far FileField(char far *window, long text)
{
    char buf[128];

    setmem(buf, 32, (char)0);
    strncpy(buf, text, 31);
    FieldText((*(int far *)XferWindow) + 158, (*(int far *)(XferWindow + 2))
        + 38, ((*(int far *)window) + (*(int far *)(window + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 46, buf);
}
