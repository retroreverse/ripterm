/* Write phone. */

extern char PhoneioFmtInvalidDirectoryD2[];  /* Format template for WritePhone */
extern char PhoneioFmtCannotSeekDirector[];  /* Format template for WritePhone */
extern char PhoneioFmtErrorWritingDirect[];  /* Format template for WritePhone */
extern long far lseek();
extern int far write();
extern int far Message();
extern int far NoDirectory();

/* Write phone. Calls NoDirectory and Message. */
int far WritePhone(int handle, int slot, long entry)
{
    if (handle == (-1)) {
        NoDirectory();
        return 0;
    }
    if (slot < 0 || slot >= 100) {
        Message(-1, PhoneioFmtInvalidDirectoryD2, slot);
        return 0;
    }
    if ((lseek(handle, (100L * ((long)slot)), 0)) == (-1L)) {
        Message(-1, PhoneioFmtCannotSeekDirector, slot);
        return 0;
    }
    if ((write(handle, entry, 100)) == (-1)) {
        Message(-1, PhoneioFmtErrorWritingDirect, slot);
        return 0;
    }
    return 1;
}
