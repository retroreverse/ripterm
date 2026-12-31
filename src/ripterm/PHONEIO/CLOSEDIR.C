/* Close directory. */

extern int PhoneHandle;
extern int far close();

void far CloseDirectory(void)
{
    if (PhoneHandle != (-1)) {
        close(PhoneHandle);
    }
    PhoneHandle = -1;
}
