/* Copy macro. */

extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();

/* Copy macro. Calls GetMemory. */
long far CopyMacro(char far *macro, long slot)
{
    long length;  /* Result from GetMemory */

    if (!macro) {
        return 0L;
    }
    if (!(length = GetMemory((strlen(slot)) + 1))) {
        return 0L;
    }
    strcpy(length, slot);
    if ((*(long far *)(macro + 4))) {
        farfree((*(long far *)(macro + 4)));
    }
    (*(long far *)(macro + 4)) = length;
    return macro;
}
