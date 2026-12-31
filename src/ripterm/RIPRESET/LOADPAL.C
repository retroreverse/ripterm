/* Write changed palette registers and enable the display. */

unsigned char cdecl __outportb__(unsigned, unsigned char);
extern char RipPalette[];  /* RIP palette shared across routines */
extern char SavedPalette[];  /* Saved palette shared across routines */
extern int far WriteAttr();

/* Write changed palette registers and enable the display. Calls WriteAttr. */
void far LoadPalette(int force)
{
    int changed, slot;  /* Changed, Passed to WriteAttr */

    changed = 0;
    slot = 0;
    do {
        if (force || (*(int *)&SavedPalette[slot << 1]) != (*(int
            *)&RipPalette[slot << 1])) {
            (*(int *)&SavedPalette[slot << 1]) = (*(int *)&RipPalette[slot <<
                1]);
            WriteAttr(slot, (*(int *)&RipPalette[slot << 1]));
            changed = 1;
        }
        slot++;
    } while (slot < 16);
    if (changed) {
        __outportb__(960, 32);  /* turn the display back on */
        __outportb__(960, (*(char *)SavedPalette));
    }
}
