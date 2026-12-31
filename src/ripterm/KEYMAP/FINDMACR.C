/* Search the macro list for a translated keystroke. */

extern long MacroHead;

long far FindMacro(long key)
{
    char far *ptr;
    char far *ptr2;

    if (MacroHead) {
        ptr = (*(char far * *)&MacroHead);
        while (ptr) {
            ptr2 = (*(char far * far *)(ptr + 8));
            if (ptr2 && (*(long far *)ptr2) == key) {
                return ptr2;
            }
            ptr = (*(char far * far *)ptr);
        }
    }
    return 0L;
}
