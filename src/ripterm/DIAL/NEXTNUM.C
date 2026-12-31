/* Look for another marked number, wrapping at the end. */

extern char Marked[], PhoneEntry[];  /* Used together in Dial */
extern int far ReadEntry();

/* Look for another marked number, wrapping at the end. Calls ReadEntry. */
int far NextNumber(int current)
{
    int i;

    for (i = current + 1; i < 100; i++) {
        if (Marked[i]) {
            if (!ReadEntry(i, PhoneEntry)) {
                if (ReadEntry(current, PhoneEntry) && Marked[current])
                    return current;
                else
                    return -1;
            } else {
                return i;
            }
        }
    }
    for (i = 0; i < current; i++) {
        if (Marked[i]) {
            if (!ReadEntry(i, PhoneEntry)) {
                if (ReadEntry(current, PhoneEntry) && Marked[current])
                    return current;
                else
                    return -1;
            } else {
                return i;
            }
        }
    }
    if (Marked[current])
        return current;
    return -1;
}
