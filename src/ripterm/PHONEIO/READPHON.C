/* Seek to a phone record and read the complete entry. */

extern char PhoneioFmtInvalidDirectoryD[];  /* Format template for ReadPhone */
extern char PhoneioFmtCantSeekDirectoryD[];  /* Format template for ReadPhone */
extern char PhoneioFmtErrorReadingDirect[];  /* Format template for ReadPhone */
extern long far lseek();
extern int far setmem(char far *, int, char);
extern int far read();
extern int far Message();
extern int far NoDirectory();

/* Seek to a phone record and read the complete entry. Calls NoDirectory and Message. */
int far ReadPhone(int handle, int slot, long entry)
{
    setmem((*(char far * *)&entry), 100, (char)0);
    if (handle == (-1)) {
        NoDirectory();
        return 0;
    }
    if (slot < 0 || slot >= 100) {
        Message(-1, PhoneioFmtInvalidDirectoryD, slot);
        return 0;
    }
    if ((lseek(handle, (100L * ((long)slot)), 0)) == (-1L)) {
        Message(-1, PhoneioFmtCantSeekDirectoryD, slot);
        return 0;
    }
    if ((read(handle, entry, 100)) == (-1)) {
        Message(-1, PhoneioFmtErrorReadingDirect, slot);
        return 0;
    }
    return 1;
}
