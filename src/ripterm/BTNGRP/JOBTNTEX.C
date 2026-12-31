/* Join button text. */

extern char far *Buttons;
extern unsigned char ButtonCount;
extern char far *WorkBuf;
extern int far farfree();
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();

int far SaveButtonText() { }

int far JoinButtonText(long text, int slot)
{
    int value;
    char far *ptr;
    long length;

    value = (*(int far *)(Buttons + (slot * 72) + 16));
    if ((*(long far *)(Buttons + (slot * 72) + 59))) {
        farfree((*(long far *)(Buttons + (slot * 72) + 59)));
        (*(long far *)(Buttons + (slot * 72) + 59)) = 0L;
    }
    if ((*(char far *)(Buttons + (slot * 72) + 18)) != 0) {
        if (!(length = GetMemory((strlen(text)) + 1))) {
            return 0;
        }
        (*(long far *)(Buttons + (slot * 72) + 59)) = length;
        strcpy(length, text);
    }
    (*(char far *)WorkBuf) = 0;
    slot = 0;
    for (; ButtonCount > slot; slot++) {
        ptr = Buttons + (slot * 72);
        if ((*(int far *)(ptr + 16)) == value && (*(int far *)(ptr + 57)) & 1
            && (*(long far *)(ptr + 59)) && (*(char far *)(ptr + 18)) != 0) {
            strcat(WorkBuf, (*(long far *)(ptr + 59)));
        }
    }
    return SaveButtonText(WorkBuf, value);
}
