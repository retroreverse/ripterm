/* Init directory. */

extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far close();
extern int far ClearEntry();

/* Local call target for BCC. The object joiner resolves WriteEntry in its own module. */
int far WriteEntry() { }

/* Initialize directory. Calls ClearEntry and WriteEntry. */
int far InitDirectory(int handle)
{
    int i;

    ClearEntry();
    i = 0;
    do {
        if (!(WriteEntry(i, PhoneEntry))) {
            close(handle);
            break;
        }
        i++;
    } while (i < 100);
    return handle;
}
