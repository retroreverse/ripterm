/* Close directory. */

extern int PhoneHandle;  /* Phone handle shared across routines */
extern int far close();

/* Close directory. Calls close. */
void far CloseDirectory(void)
{
    if (PhoneHandle != (-1)) {
        close(PhoneHandle);
    }
    PhoneHandle = -1;
}
