/* Read app. */

extern char AppRecord[];  /* App record shared across routines */
extern int far lseek();
extern int far read();

/* Read app. Calls lseek and read. */
int far ReadApp(int handle, int slot)
{
    if (slot < 0 || slot >= 10) {
        return 0;
    }
    lseek(handle, (((long)slot) << 7), 0);
    if ((read(handle, AppRecord, 128)) != 128) {
        return 0;
    }
    return 1;
}
