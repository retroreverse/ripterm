/* Write app. */

extern char AppRecord[];  /* App record shared across routines */
extern int far lseek();
extern int far write();

/* Write app. Calls lseek and write. */
int far WriteApp(int handle, int slot)
{
    if (slot < 0 || slot >= 10) {
        return 0;
    }
    lseek(handle, (((long)slot) << 7), 0);
    if ((write(handle, AppRecord, 128)) != 128) {
        return 0;
    }
    return 1;
}
